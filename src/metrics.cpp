#include "mini_lsm/metrics.h"
#include <sstream>

namespace mini_lsm {

std::string Metrics::ToString() const {
  std::ostringstream oss;
  oss << "Metrics:\n"
      << "  SSTables: " << num_sstables << "\n"
      << "  Memtable size: " << memtable_size << " bytes\n"
      << "  Total keys: " << total_keys << "\n"
      << "  Compactions: " << num_compactions << "\n"
      << "  Flushes: " << num_flushes;
  return oss.str();
}

} // namespace mini_lsm
