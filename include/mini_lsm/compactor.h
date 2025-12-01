#pragma once

#include "mini_lsm/sstable.h"
#include <memory>
#include <string>
#include <vector>

namespace mini_lsm {

class Compactor {
public:
  static void Compact(const std::vector<std::string> &input_files,
                      const std::string &output_file);

private:
  struct Entry {
    std::string key;
    std::string value;
    int file_index;

    bool operator>(const Entry &other) const {
      if (key != other.key)
        return key > other.key;
      return file_index < other.file_index;
    }
  };
};

} // namespace mini_lsm
