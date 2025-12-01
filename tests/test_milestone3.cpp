#include "mini_lsm/kvstore.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace mini_lsm;

void test_lookup_memtable_and_sstables() {
  std::cout << "Running test_lookup_memtable_and_sstables..." << std::endl;

  const std::string data_dir = "test_lookup_data";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir, 50);

  store.Put("key1", "old_value1");
  store.Put("key2", "old_value2");
  store.Flush();

  store.Put("key3", "old_value3");
  store.Put("key4", "old_value4");
  store.Flush();

  store.Put("key1", "new_value1");
  store.Put("key5", "memtable_value");

  assert(store.Get("key1").value() == "new_value1");
  assert(store.Get("key2").value() == "old_value2");
  assert(store.Get("key3").value() == "old_value3");
  assert(store.Get("key4").value() == "old_value4");
  assert(store.Get("key5").value() == "memtable_value");

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Lookups across memtable + SSTables work" << std::endl;
}

void test_overwritten_keys() {
  std::cout << "Running test_overwritten_keys..." << std::endl;

  const std::string data_dir = "test_overwrite_data";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir, 40);

  store.Put("key", "v1");
  store.Flush();

  store.Put("key", "v2");
  store.Flush();

  store.Put("key", "v3");

  assert(store.Get("key").value() == "v3");

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Newest value wins for overwritten keys" << std::endl;
}

void test_deleted_then_recreated() {
  std::cout << "Running test_deleted_then_recreated..." << std::endl;

  const std::string data_dir = "test_delete_recreate_data";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir, 40);

  store.Put("key", "original");
  store.Flush();

  store.Delete("key");
  store.Flush();

  assert(!store.Get("key").has_value());

  store.Put("key", "recreated");
  assert(store.Get("key").value() == "recreated");

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Deleted then recreated keys work" << std::endl;
}

void test_binary_search_efficiency() {
  std::cout << "Running test_binary_search_efficiency..." << std::endl;

  const std::string data_dir = "test_binary_search_data";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir, 1000);

  for (int i = 0; i < 100; i++) {
    store.Put("key" + std::to_string(i), "value" + std::to_string(i));
  }
  store.Flush();

  for (int i = 0; i < 100; i++) {
    assert(store.Get("key" + std::to_string(i)).value() ==
           "value" + std::to_string(i));
  }

  assert(!store.Get("nonexistent").has_value());

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Binary search works efficiently" << std::endl;
}

void test_newest_to_oldest_order() {
  std::cout << "Running test_newest_to_oldest_order..." << std::endl;

  const std::string data_dir = "test_order_data";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 30);

    store.Put("a", "sst0");
    store.Flush();

    store.Put("b", "sst1");
    store.Flush();

    store.Put("a", "sst2");
    store.Flush();

    assert(store.Get("a").value() == "sst2");
    assert(store.Get("b").value() == "sst1");
  }

  {
    KVStore store(data_dir, 30);
    assert(store.Get("a").value() == "sst2");
    assert(store.Get("b").value() == "sst1");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Newest→oldest search order works" << std::endl;
}

int main() {
  std::cout << "=== SSTable Reader & Lookup Tests (Milestone 3) ==="
            << std::endl;
  std::cout << std::endl;

  try {
    test_lookup_memtable_and_sstables();
    test_overwritten_keys();
    test_deleted_then_recreated();
    test_binary_search_efficiency();
    test_newest_to_oldest_order();

    std::cout << std::endl;
    std::cout << "=== All Milestone 3 tests passed! ===" << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return 1;
  }
}
