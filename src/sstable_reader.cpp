#include "mini_lsm/sstable.h"
#include <algorithm>

namespace mini_lsm {

SSTableReader::SSTableReader(const std::string &filename)
    : filename_(filename) {
  file_.open(filename, std::ios::binary);
  if (file_.is_open()) {
    LoadIndex();
  }
}

SSTableReader::~SSTableReader() {
  if (file_.is_open()) {
    file_.close();
  }
}

void SSTableReader::LoadIndex() {
  file_.seekg(0, std::ios::end);
  uint64_t file_size = file_.tellg();
  if (file_size < sizeof(uint64_t))
    return;

  file_.seekg(-static_cast<int>(sizeof(uint64_t)), std::ios::end);
  uint64_t index_offset;
  file_.read(reinterpret_cast<char *>(&index_offset), sizeof(index_offset));

  data_end_offset_ = index_offset;
  file_.seekg(index_offset, std::ios::beg);

  while (file_.tellg() <
         static_cast<std::streampos>(file_size - sizeof(uint64_t))) {
    uint32_t key_len;
    if (!file_.read(reinterpret_cast<char *>(&key_len), sizeof(key_len)))
      break;

    std::string key(key_len, '\0');
    file_.read(&key[0], key_len);

    uint64_t offset;
    file_.read(reinterpret_cast<char *>(&offset), sizeof(offset));

    index_.push_back({key, offset});
  }
}

std::optional<std::string> SSTableReader::Get(const std::string &key) {
  if (!file_.is_open() || index_.empty())
    return std::nullopt;

  auto it = std::lower_bound(index_.begin(), index_.end(), key,
                             [](const IndexEntry &entry, const std::string &k) {
                               return entry.key < k;
                             });

  uint64_t start_offset, end_offset;

  if (it == index_.end()) {
    if (key < index_[0].key)
      return std::nullopt;
    start_offset = index_.back().offset;
    end_offset = data_end_offset_;
  } else if (it->key == key) {
    start_offset = it->offset;
    end_offset = (it + 1 != index_.end()) ? (it + 1)->offset : data_end_offset_;
  } else {
    if (it == index_.begin())
      return std::nullopt;
    --it;
    start_offset = it->offset;
    end_offset = (it + 1 != index_.end()) ? (it + 1)->offset : data_end_offset_;
  }

  return ScanBlock(start_offset, end_offset, key);
}

std::optional<std::string>
SSTableReader::ScanBlock(uint64_t start, uint64_t end, const std::string &key) {
  file_.clear();
  file_.seekg(start, std::ios::beg);

  while (file_.tellg() < static_cast<std::streampos>(end)) {
    uint32_t k_len;
    if (!file_.read(reinterpret_cast<char *>(&k_len), sizeof(k_len)))
      break;

    std::string k(k_len, '\0');
    file_.read(&k[0], k_len);

    uint32_t v_len;
    file_.read(reinterpret_cast<char *>(&v_len), sizeof(v_len));

    std::string v(v_len, '\0');
    file_.read(&v[0], v_len);

    if (k == key) {
      return v;
    }
    if (k > key)
      break;
  }

  return std::nullopt;
}

} // namespace mini_lsm
