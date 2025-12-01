#include "mini_lsm/kvstore.h"
#include "mini_lsm/sstable.h"
#include <cassert>
#include <filesystem>
#include <iostream>
#include <map>

using namespace mini_lsm;

void test_sstable_tombstone_simple() {
  std::cout << "Running test_sstable_tombstone_simple..." << std::endl;

  const std::string data_dir = "test_tombstone_simple";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 1000);
    store.Put("key1", "value1");
    store.Put("key2", "value2");
    store.Flush();

    std::cout << "After first flush, key1="
              << store.Get("key1").value_or("NOT_FOUND") << std::endl;

    store.Delete("key1");

    std::cout << "After delete (in memtable), key1="
              << (store.Get("key1").has_value() ? store.Get("key1").value()
                                                : "NOT_FOUND")
              << std::endl;

    store.Flush();

    std::cout << "After second flush, key1="
              << (store.Get("key1").has_value() ? store.Get("key1").value()
                                                : "NOT_FOUND")
              << std::endl;
  }

  {
    KVStore store(data_dir, 1000);
    std::cout << "After restart, key1="
              << (store.Get("key1").has_value() ? store.Get("key1").value()
                                                : "NOT_FOUND")
              << std::endl;
    std::cout << "After restart, key2="
              << store.Get("key2").value_or("NOT_FOUND") << std::endl;

    assert(!store.Get("key1").has_value());
    assert(store.Get("key2").value() == "value2");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Tombstones work" << std::endl;
}

int main() {
  try {
    test_sstable_tombstone_simple();
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed: " << e.what() << std::endl;
    return 1;
  }
}
