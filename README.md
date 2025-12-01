# Mini-LSM - Complete! 🎉

A minimal **LSM-tree key-value store** implemented in C++17.

## Overview

Mini-LSM demonstrates the fundamental components behind log-structured merge-tree (LSM) databases like LevelDB and RocksDB. This educational project provides a clean, understandable codebase showing how modern write-optimized KV stores work internally.

## Features

### Core Components
- ✅ **Memtable** - In-memory sorted structure (`std::map`)
- ✅ **Write-Ahead Log (WAL)** - Durability with crash recovery
- ✅ **SSTable** - Immutable sorted files with sparse indexing
- ✅ **Compaction** - Merge SSTables, remove tombstones
- ✅ **Iterator** - Range scan support

### Tools
- ✅ **CLI** - Interactive database shell
- ✅ **Benchmark** - Performance testing harness
- ✅ **Metrics** - Operational visibility

## Quick Start

### Build
```bash
mkdir build && cd build
cmake ..
make
```

### Run Tests (30 tests)
```bash
./tests/test_kvstore      # 8 tests
./tests/test_wal          # 6 tests
./tests/test_sstable      # 6 tests
./tests/test_milestone3   # 5 tests
./tests/test_compaction   # 5 tests
```

### Run CLI
```bash
./mini-lsm-cli [data_dir]
```

Example session:
```
mini-lsm> put name Alice
OK
mini-lsm> get name
Alice
mini-lsm> scan
name => Alice
(1 keys)
mini-lsm> metrics
Metrics:
  SSTables: 0
  Memtable size: 10 bytes
  Total keys: 1
  Compactions: 0
  Flushes: 0
```

### Run Benchmark
```bash
./mini-lsm-benchmark
```

Results:
```
Write: ~126K ops/sec
Read:  ~76K ops/sec
Scan:  ~256K keys/sec
```

## Architecture

### Write Path
```
Put(key, value)
  ↓
WAL.Append()  ← Durability
  ↓
Memtable.Insert()
  ↓
[Size > Threshold?]
  ↓
Flush to SSTable
  ↓
[Too many SSTables?]
  ↓
Compact
```

### Read Path
```
Get(key)
  ↓
Check Memtable
  ↓ (not found)
Check SSTables (newest → oldest)
  ↓
Binary search index
  ↓
Scan block
  ↓
Return value
```

### SSTable Format
```
[Data Section]
  Entry: [key_len][key][val_len][value]
  ...

[Index Section] (sparse, every 16 entries)
  Entry: [key_len][key][offset]
  ...

[Footer]
  [index_offset]
```

## API

```cpp
#include "mini_lsm/kvstore.h"

// Open database
KVStore store("data_dir", memtable_size, max_sstables);

// Write
store.Put("key", "value");
store.Delete("key");

// Read
auto value = store.Get("key");
if (value.has_value()) {
  std::cout << value.value();
}

// Scan
auto it = store.NewIterator();
for (it->SeekToFirst(); it->Valid(); it->Next()) {
  std::cout << it->Key() << " => " << it->Value();
}

// Maintenance
store.Flush();    // Force memtable flush
store.Compact();  // Force compaction

// Metrics
Metrics m = store.GetMetrics();
std::cout << m.ToString();
```

## Performance

**Characteristics:**
- **Write:** O(log n) + amortized O(n) flush
- **Read:** O(log n + k*(log m + b))
  - k = SSTables
  - m = index size
  - b = block size
- **Scan:** O(N) where N = total keys
- **Space:** Memtable + WAL + SSTables

**Optimizations:**
- Sparse indexing (every 16th key)
- Binary search in index
- Newest-first search order
- Automatic compaction


## What This Project Demonstrates

1. **LSM Write Path:** WAL → Memtable → SSTable
2. **LSM Read Path:** Memtable → SSTables (newest first)
3. **SSTable Format:** Sorted entries + sparse index
4. **Compaction:** Merge files, remove obsolete data
5. **Crash Recovery:** WAL replay on startup
6. **Range Scans:** Iterator over merged data

## Future Enhancements

- **Bloom Filters:** Skip SSTables without key
- **Leveled Compaction:** Separate levels with size limits
- **Compression:** Reduce SSTable size
- **Background Compaction:** Non-blocking
- **MVCC:** Snapshot isolation
- **Block Cache:** Reduce disk I/O

## Requirements

- C++17 compatible compiler (clang++ or g++)
- CMake 3.10+
- macOS, Linux, or Windows (WSL)

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for development guidelines.

## License

MIT License - See [LICENSE](LICENSE) for details.

## Acknowledgments

Inspired by:
- [LevelDB](https://github.com/google/leveldb)
- [RocksDB](https://github.com/facebook/rocksdb)
- [mini-lsm (Rust)](https://github.com/skyzh/mini-lsm)

---

**Status:** All 5 milestones complete! 30/30 tests passing. 🎉
