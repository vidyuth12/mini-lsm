#pragma once

#include <cstddef>
#include <string>

namespace mini_lsm {

struct Metrics {
  size_t num_sstables = 0;
  size_t memtable_size = 0;
  size_t total_keys = 0;
  size_t num_compactions = 0;
  size_t num_flushes = 0;

  std::string ToString() const;
};

} // namespace mini_lsm
