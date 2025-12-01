#pragma once

#include "mini_lsm/compactor.h"
#include "mini_lsm/iterator.h"
#include "mini_lsm/metrics.h"
#include "mini_lsm/sstable.h"
#include "mini_lsm/wal.h"
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace mini_lsm {

class KVStore {
public:
  explicit KVStore(const std::string &data_dir,
                   size_t memtable_size_threshold = 1024 * 1024,
                   size_t max_sstables = 4);
  ~KVStore() = default;

  void Put(const std::string &key, const std::string &value);
  std::optional<std::string> Get(const std::string &key);
  void Delete(const std::string &key);

  std::unique_ptr<Iterator> NewIterator();
  Metrics GetMetrics() const;

  size_t Size() const;
  void Clear();
  void Flush();
  void Compact();

private:
  std::string data_dir_;
  size_t memtable_size_threshold_;
  size_t memtable_size_;
  size_t max_sstables_;
  int next_sst_id_;

  std::map<std::string, std::string> memtable_;
  std::unique_ptr<WAL> wal_;
  std::vector<std::unique_ptr<SSTableReader>> sstables_;
  std::vector<std::string> sstable_paths_;
  mutable std::mutex mutex_;

  size_t num_compactions_ = 0;
  size_t num_flushes_ = 0;

  void MaybeFlush();
  void FlushMemtable();
  void MaybeCompact();
  void CompactInternal();
  void LoadSSTables();
  std::string GetSSTablePath(int id) const;
  std::string GetWALPath() const;
};

} // namespace mini_lsm
