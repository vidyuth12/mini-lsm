#include "mini_lsm/kvstore.h"
#include <chrono>
#include <iostream>
#include <random>

using namespace mini_lsm;

std::string random_string(size_t length) {
  static const char charset[] =
      "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> dis(0, sizeof(charset) - 2);

  std::string result;
  result.reserve(length);
  for (size_t i = 0; i < length; i++) {
    result += charset[dis(gen)];
  }
  return result;
}

void benchmark_puts(KVStore &store, int num_ops, int key_size, int value_size) {
  std::cout << "\nBenchmark: " << num_ops << " random PUTs\n";
  std::cout << "Key size: " << key_size << " bytes, Value size: " << value_size
            << " bytes\n";

  auto start = std::chrono::high_resolution_clock::now();

  for (int i = 0; i < num_ops; i++) {
    std::string key = random_string(key_size);
    std::string value = random_string(value_size);
    store.Put(key, value);
  }

  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  double ops_per_sec = (num_ops * 1000.0) / duration.count();
  std::cout << "Time: " << duration.count() << " ms\n";
  std::cout << "Throughput: " << static_cast<int>(ops_per_sec) << " ops/sec\n";
}

void benchmark_gets(KVStore &store, const std::vector<std::string> &keys) {
  std::cout << "\nBenchmark: " << keys.size() << " random GETs\n";

  auto start = std::chrono::high_resolution_clock::now();

  int found = 0;
  for (const auto &key : keys) {
    if (store.Get(key).has_value()) {
      found++;
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  double ops_per_sec = (keys.size() * 1000.0) / duration.count();
  std::cout << "Time: " << duration.count() << " ms\n";
  std::cout << "Throughput: " << static_cast<int>(ops_per_sec) << " ops/sec\n";
  std::cout << "Found: " << found << "/" << keys.size() << "\n";
}

void benchmark_scan(KVStore &store) {
  std::cout << "\nBenchmark: Full scan\n";

  auto start = std::chrono::high_resolution_clock::now();

  auto it = store.NewIterator();
  int count = 0;
  for (it->SeekToFirst(); it->Valid(); it->Next()) {
    count++;
  }

  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  std::cout << "Time: " << duration.count() << " ms\n";
  std::cout << "Keys scanned: " << count << "\n";
}

int main() {
  std::cout << "=== Mini-LSM Benchmark ===" << std::endl;

  const std::string data_dir = "benchmark_data";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir, 1024 * 1024, 4);

  const int num_ops = 10000;
  const int key_size = 16;
  const int value_size = 100;

  std::vector<std::string> keys;
  keys.reserve(num_ops);
  for (int i = 0; i < num_ops; i++) {
    keys.push_back(random_string(key_size));
  }

  std::cout << "\n--- Write Performance ---";
  benchmark_puts(store, num_ops, key_size, value_size);

  std::cout << "\n--- Read Performance ---";
  benchmark_gets(store, keys);

  std::cout << "\n--- Scan Performance ---";
  benchmark_scan(store);

  std::cout << "\n--- Final Metrics ---\n";
  std::cout << store.GetMetrics().ToString() << "\n";

  std::filesystem::remove_all(data_dir);

  return 0;
}
