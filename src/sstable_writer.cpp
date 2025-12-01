#include "mini_lsm/sstable.h"
#include <filesystem>

namespace mini_lsm {

static const uint32_t INDEX_INTERVAL = 16;

SSTableWriter::SSTableWriter(const std::string &filename)
    : filename_(filename), temp_filename_(filename + ".tmp") {}

SSTableWriter::~SSTableWriter() {
  if (std::filesystem::exists(temp_filename_)) {
    std::filesystem::remove(temp_filename_);
  }
}

void SSTableWriter::Write(const std::map<std::string, std::string> &data) {
  std::ofstream file(temp_filename_, std::ios::binary);
  if (!file.is_open())
    return;

  std::vector<std::pair<std::string, uint64_t>> index;
  uint64_t offset = 0;
  uint32_t count = 0;

  for (const auto &[key, value] : data) {
    if (count % INDEX_INTERVAL == 0) {
      index.push_back({key, offset});
    }

    uint32_t key_len = key.size();
    uint32_t val_len = value.size();

    file.write(reinterpret_cast<const char *>(&key_len), sizeof(key_len));
    file.write(key.data(), key_len);
    file.write(reinterpret_cast<const char *>(&val_len), sizeof(val_len));
    file.write(value.data(), val_len);

    offset += sizeof(key_len) + key_len + sizeof(val_len) + val_len;
    count++;
  }

  uint64_t index_offset = offset;

  for (const auto &[key, off] : index) {
    uint32_t key_len = key.size();
    file.write(reinterpret_cast<const char *>(&key_len), sizeof(key_len));
    file.write(key.data(), key_len);
    file.write(reinterpret_cast<const char *>(&off), sizeof(off));
  }

  file.write(reinterpret_cast<const char *>(&index_offset),
             sizeof(index_offset));
  file.close();

  std::filesystem::rename(temp_filename_, filename_);
}

} // namespace mini_lsm
