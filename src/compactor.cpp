#include "mini_lsm/compactor.h"
#include <algorithm>
#include <map>
#include <queue>

namespace mini_lsm {

void Compactor::Compact(const std::vector<std::string> &input_files,
                        const std::string &output_file) {
  std::map<std::string, std::string> merged;

  for (int i = static_cast<int>(input_files.size()) - 1; i >= 0; i--) {
    std::ifstream file(input_files[i], std::ios::binary);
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

      if (merged.find(key) == merged.end()) {
        merged[key] = value;
      }
    }
  }

  std::map<std::string, std::string> non_tombstones;
  for (const auto &[key, value] : merged) {
    if (!value.empty()) {
      non_tombstones[key] = value;
    }
  }

  SSTableWriter writer(output_file);
  writer.Write(non_tombstones);
}

} // namespace mini_lsm
