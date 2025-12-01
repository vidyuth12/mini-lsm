#include "mini_lsm/kvstore.h"
#include <filesystem>
#include <regex>

namespace mini_lsm {

KVStore::KVStore(const std::string &data_dir, size_t memtable_size_threshold,
                 size_t max_sstables)
    : data_dir_(data_dir), memtable_size_threshold_(memtable_size_threshold),
      memtable_size_(0), max_sstables_(max_sstables), next_sst_id_(0) {

  std::filesystem::create_directories(data_dir_);

  LoadSSTables();

  wal_ = std::make_unique<WAL>(GetWALPath());
  wal_->Replay([this](const std::string &key, const std::string &value) {
    if (value.empty()) {
      auto it = memtable_.find(key);
      if (it != memtable_.end()) {
        memtable_size_ -= it->first.size() + it->second.size();
        memtable_.erase(it);
      }
    } else {
      auto it = memtable_.find(key);
      if (it != memtable_.end()) {
        memtable_size_ -= it->second.size();
        memtable_size_ += value.size();
        it->second = value;
      } else {
        memtable_size_ += key.size() + value.size();
        memtable_[key] = value;
      }
    }
  });
}

void KVStore::Put(const std::string &key, const std::string &value) {
  std::lock_guard<std::mutex> lock(mutex_);
  wal_->Append(key, value);

  auto it = memtable_.find(key);
  if (it != memtable_.end()) {
    memtable_size_ -= it->second.size();
    memtable_size_ += value.size();
    it->second = value;
  } else {
    memtable_size_ += key.size() + value.size();
    memtable_[key] = value;
  }

  MaybeFlush();
}

std::optional<std::string> KVStore::Get(const std::string &key) {
  std::lock_guard<std::mutex> lock(mutex_);

  auto it = memtable_.find(key);
  if (it != memtable_.end()) {
    return it->second.empty() ? std::nullopt
                              : std::optional<std::string>(it->second);
  }

  for (auto rit = sstables_.rbegin(); rit != sstables_.rend(); ++rit) {
    auto result = (*rit)->Get(key);
    if (result.has_value()) {
      return result->empty() ? std::nullopt : result;
    }
  }

  return std::nullopt;
}

void KVStore::Delete(const std::string &key) {
  std::lock_guard<std::mutex> lock(mutex_);
  wal_->Append(key, "");

  auto it = memtable_.find(key);
  if (it != memtable_.end()) {
    memtable_size_ -= it->second.size();
    it->second = "";
  } else {
    memtable_size_ += key.size();
    memtable_[key] = "";
  }

  MaybeFlush();
}

size_t KVStore::Size() const {
  std::lock_guard<std::mutex> lock(mutex_);
  size_t count = 0;
  for (const auto &[k, v] : memtable_) {
    if (!v.empty())
      count++;
  }
  return count;
}

void KVStore::Clear() {
  std::lock_guard<std::mutex> lock(mutex_);
  wal_->Clear();
  memtable_.clear();
  memtable_size_ = 0;
}

std::unique_ptr<Iterator> KVStore::NewIterator() {
  std::lock_guard<std::mutex> lock(mutex_);

  std::map<std::string, std::string> merged;

  for (const auto &[key, value] : memtable_) {
    if (!value.empty()) {
      merged[key] = value;
    }
  }

  for (auto rit = sstables_.rbegin(); rit != sstables_.rend(); ++rit) {
    std::ifstream file(sstable_paths_[std::distance(sstables_.rbegin(), rit)],
                       std::ios::binary);
    if (!file.is_open())
      continue;

    file.seekg(0, std::ios::end);
    uint64_t file_size = file.tellg();
    if (file_size < sizeof(uint64_t))
      continue;

    file.seekg(-static_cast<int>(sizeof(uint64_t)), std::ios::end);
    uint64_t index_offset;
    file.read(reinterpret_cast<char *>(&index_offset), sizeof(index_offset));

    file.seekg(0, std::ios::beg);

    while (file.tellg() < static_cast<std::streampos>(index_offset)) {
      uint32_t key_len;
      if (!file.read(reinterpret_cast<char *>(&key_len), sizeof(key_len)))
        break;

      std::string key(key_len, '\0');
      file.read(&key[0], key_len);

      uint32_t val_len;
      file.read(reinterpret_cast<char *>(&val_len), sizeof(val_len));

      std::string value(val_len, '\0');
      file.read(&value[0], val_len);

      if (merged.find(key) == merged.end() && !value.empty()) {
        merged[key] = value;
      }
    }
  }

  return std::make_unique<KVStoreIterator>(merged);
}

Metrics KVStore::GetMetrics() const {
  std::lock_guard<std::mutex> lock(mutex_);

  Metrics m;
  m.num_sstables = sstables_.size();
  m.memtable_size = memtable_size_;

  size_t count = 0;
  for (const auto &[k, v] : memtable_) {
    if (!v.empty())
      count++;
  }
  m.total_keys = count;

  m.num_compactions = num_compactions_;
  m.num_flushes = num_flushes_;

  return m;
}

void KVStore::Flush() {
  std::lock_guard<std::mutex> lock(mutex_);
  FlushMemtable();
}

void KVStore::Compact() {
  std::lock_guard<std::mutex> lock(mutex_);
  CompactInternal();
}

void KVStore::CompactInternal() {
  if (sstables_.size() < 2)
    return;

  std::string compacted_path = GetSSTablePath(next_sst_id_++);
  Compactor::Compact(sstable_paths_, compacted_path);

  for (const auto &path : sstable_paths_) {
    std::filesystem::remove(path);
  }

  sstables_.clear();
  sstable_paths_.clear();

  sstables_.push_back(std::make_unique<SSTableReader>(compacted_path));
  sstable_paths_.push_back(compacted_path);

  num_compactions_++;
}

void KVStore::MaybeFlush() {
  if (memtable_size_ >= memtable_size_threshold_) {
    FlushMemtable();
  }
}

void KVStore::FlushMemtable() {
  if (memtable_.empty())
    return;

  std::string sst_path = GetSSTablePath(next_sst_id_++);
  SSTableWriter writer(sst_path);
  writer.Write(memtable_);

  sstables_.push_back(std::make_unique<SSTableReader>(sst_path));
  sstable_paths_.push_back(sst_path);

  memtable_.clear();
  memtable_size_ = 0;
  wal_->Clear();

  num_flushes_++;

  MaybeCompact();
}

void KVStore::MaybeCompact() {
  if (sstables_.size() > max_sstables_) {
    CompactInternal();
  }
}

void KVStore::LoadSSTables() {
  if (!std::filesystem::exists(data_dir_))
    return;

  std::vector<int> ids;
  std::regex sst_regex("sst_(\\d+)\\.sst");

  for (const auto &entry : std::filesystem::directory_iterator(data_dir_)) {
    std::string filename = entry.path().filename().string();
    std::smatch match;
    if (std::regex_match(filename, match, sst_regex)) {
      ids.push_back(std::stoi(match[1]));
    }
  }

  std::sort(ids.begin(), ids.end());

  for (int id : ids) {
    std::string path = GetSSTablePath(id);
    sstables_.push_back(std::make_unique<SSTableReader>(path));
    sstable_paths_.push_back(path);
    if (id >= next_sst_id_) {
      next_sst_id_ = id + 1;
    }
  }
}

std::string KVStore::GetSSTablePath(int id) const {
  return (std::filesystem::path(data_dir_) /
          ("sst_" + std::to_string(id) + ".sst"))
      .string();
}

std::string KVStore::GetWALPath() const {
  return (std::filesystem::path(data_dir_) / "wal.log").string();
}

} // namespace mini_lsm
