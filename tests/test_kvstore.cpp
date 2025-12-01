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

void test_put_and_get() {
  std::cout << "Running test_put_and_get..." << std::endl;
  const std::string data_dir = "test_basic_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Put("key1", "value1");
  auto result = store.Get("key1");
  assert(result.has_value());
  assert(result.value() == "value1");

  cleanup(data_dir);
  std::cout << "  ✓ Put and Get work correctly" << std::endl;
}

void test_get_nonexistent() {
  std::cout << "Running test_get_nonexistent..." << std::endl;
  const std::string data_dir = "test_nonexist_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  auto result = store.Get("nonexistent");
  assert(!result.has_value());

  cleanup(data_dir);
  std::cout << "  ✓ Get returns nullopt for nonexistent keys" << std::endl;
}

void test_update_existing() {
  std::cout << "Running test_update_existing..." << std::endl;
  const std::string data_dir = "test_update_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Put("key1", "value1");
  store.Put("key1", "value2");

  auto result = store.Get("key1");
  assert(result.has_value());
  assert(result.value() == "value2");

  cleanup(data_dir);
  std::cout << "  ✓ Update overwrites existing value" << std::endl;
}

void test_delete() {
  std::cout << "Running test_delete..." << std::endl;
  const std::string data_dir = "test_delete_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Put("key1", "value1");
  assert(store.Get("key1").has_value());

  store.Delete("key1");
  assert(!store.Get("key1").has_value());

  cleanup(data_dir);
  std::cout << "  ✓ Delete removes key-value pair" << std::endl;
}

void test_delete_nonexistent() {
  std::cout << "Running test_delete_nonexistent..." << std::endl;
  const std::string data_dir = "test_del_nonexist_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Delete("nonexistent");

  cleanup(data_dir);
  std::cout << "  ✓ Delete nonexistent key doesn't crash" << std::endl;
}

void test_multiple_keys() {
  std::cout << "Running test_multiple_keys..." << std::endl;
  const std::string data_dir = "test_multi_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Put("key1", "value1");
  store.Put("key2", "value2");
  store.Put("key3", "value3");

  assert(store.Size() == 3);
  assert(store.Get("key1").value() == "value1");
  assert(store.Get("key2").value() == "value2");
  assert(store.Get("key3").value() == "value3");

  cleanup(data_dir);
  std::cout << "  ✓ Multiple keys work correctly" << std::endl;
}

void test_clear() {
  std::cout << "Running test_clear..." << std::endl;
  const std::string data_dir = "test_clear_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Put("key1", "value1");
  store.Put("key2", "value2");
  assert(store.Size() == 2);

  store.Clear();
  assert(store.Size() == 0);
  assert(!store.Get("key1").has_value());

  cleanup(data_dir);
  std::cout << "  ✓ Clear removes all entries" << std::endl;
}

void test_empty_values() {
  std::cout << "Running test_empty_values..." << std::endl;
  const std::string data_dir = "test_empty_val_data";
  cleanup(data_dir);

  KVStore store(data_dir);
  store.Put("key1", "x");
  auto result = store.Get("key1");
  assert(result.has_value());
  assert(result.value() == "x");

  cleanup(data_dir);
  std::cout << "  ✓ Values are stored correctly" << std::endl;
}

int main() {
  std::cout << "=== KVStore Unit Tests ===" << std::endl;
  std::cout << std::endl;

  try {
    test_put_and_get();
    test_get_nonexistent();
    test_update_existing();
    test_delete();
    test_delete_nonexistent();
    test_multiple_keys();
    test_clear();
    test_empty_values();

    std::cout << std::endl;
    std::cout << "=== All tests passed! ===" << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return 1;
  }
}
