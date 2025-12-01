#include "mini_lsm/kvstore.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace mini_lsm;

void cleanup(const std::string &path) {
  if (std::filesystem::is_directory(path)) {
    std::filesystem::remove_all(path);
  } else {
    std::filesystem::remove(path);
  }
}

void test_basic_wal_persistence() {
  std::cout << "Running test_basic_wal_persistence..." << std::endl;

  const std::string data_dir = "test_basic_wal_data";
  cleanup(data_dir);

  {
    KVStore store(data_dir);
    store.Put("key1", "value1");
    store.Put("key2", "value2");
  }

  {
    KVStore store(data_dir);
    assert(store.Get("key1").value() == "value1");
    assert(store.Get("key2").value() == "value2");
  }

  cleanup(data_dir);
  std::cout << "  ✓ Data persists across restarts" << std::endl;
}

void test_wal_replay_order() {
  std::cout << "Running test_wal_replay_order..." << std::endl;

  const std::string data_dir = "test_order_data";
  cleanup(data_dir);

  {
    KVStore store(data_dir);
    store.Put("key1", "value1");
    store.Put("key1", "value2");
    store.Put("key1", "value3");
  }

  {
    KVStore store(data_dir);
    assert(store.Get("key1").value() == "value3");
  }

  cleanup(data_dir);
  std::cout << "  ✓ WAL replay preserves update order" << std::endl;
}

void test_wal_delete_recovery() {
  std::cout << "Running test_wal_delete_recovery..." << std::endl;

  const std::string data_dir = "test_delete_wal_data";
  cleanup(data_dir);

  {
    KVStore store(data_dir);
    store.Put("key1", "value1");
    store.Put("key2", "value2");
    store.Delete("key1");
  }

  {
    KVStore store(data_dir);
    assert(!store.Get("key1").has_value());
    assert(store.Get("key2").value() == "value2");
    assert(store.Size() == 1);
  }

  cleanup(data_dir);
  std::cout << "  ✓ Deletes are recovered correctly" << std::endl;
}

void test_empty_wal() {
  std::cout << "Running test_empty_wal..." << std::endl;

  const std::string data_dir = "test_empty_wal_data";
  cleanup(data_dir);

  {
    KVStore store(data_dir);
    assert(store.Size() == 0);
  }

  cleanup(data_dir);
  std::cout << "  ✓ Empty WAL doesn't crash" << std::endl;
}

void test_crash_recovery() {
  std::cout << "Running test_crash_recovery..." << std::endl;

  const std::string data_dir = "test_crash_data";
  cleanup(data_dir);

  {
    KVStore store(data_dir);
    store.Put("before_crash", "data1");
    store.Put("also_before", "data2");
  }

  {
    KVStore store(data_dir);
    assert(store.Get("before_crash").value() == "data1");
    assert(store.Get("also_before").value() == "data2");

    store.Put("after_recovery", "data3");
    assert(store.Size() == 3);
  }

  {
    KVStore store(data_dir);
    assert(store.Get("before_crash").value() == "data1");
    assert(store.Get("also_before").value() == "data2");
    assert(store.Get("after_recovery").value() == "data3");
  }

  cleanup(data_dir);
  std::cout << "  ✓ Multiple crash/recovery cycles work" << std::endl;
}

void test_large_values() {
  std::cout << "Running test_large_values..." << std::endl;

  const std::string data_dir = "test_large_data";
  cleanup(data_dir);

  std::string large_value(10000, 'x');

  {
    KVStore store(data_dir);
    store.Put("large", large_value);
  }

  {
    KVStore store(data_dir);
    assert(store.Get("large").value() == large_value);
  }

  cleanup(data_dir);
  std::cout << "  ✓ Large values persist correctly" << std::endl;
}

int main() {
  std::cout << "=== WAL Durability Tests (Milestone 1) ===" << std::endl;
  std::cout << std::endl;

  try {
    test_basic_wal_persistence();
    test_wal_replay_order();
    test_wal_delete_recovery();
    test_empty_wal();
    test_crash_recovery();
    test_large_values();

    std::cout << std::endl;
    std::cout << "=== All WAL tests passed! ===" << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return 1;
  }
}
