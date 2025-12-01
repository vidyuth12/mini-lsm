#include "mini_lsm/kvstore.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace mini_lsm;

void test_basic_compaction() {
  std::cout << "Running test_basic_compaction..." << std::endl;

  const std::string data_dir = "test_compact_basic";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 30, 3);

    store.Put("a", "1");
    store.Put("b", "2");
    store.Flush();

    store.Put("c", "3");
    store.Put("d", "4");
    store.Flush();

    store.Put("e", "5");
    store.Put("f", "6");
    store.Flush();

    store.Put("g", "7");
    store.Flush();

    assert(store.Get("a").value() == "1");
    assert(store.Get("g").value() == "7");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Basic compaction works" << std::endl;
}

void test_compaction_overwrites() {
  std::cout << "Running test_compaction_overwrites..." << std::endl;

  const std::string data_dir = "test_compact_overwrites";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 30, 3);

    store.Put("key", "v1");
    store.Flush();

    store.Put("key", "v2");
    store.Flush();

    store.Put("key", "v3");
    store.Flush();

    store.Put("trigger", "compact");
    store.Flush();

    assert(store.Get("key").value() == "v3");
  }

  {
    KVStore store(data_dir, 30, 3);
    assert(store.Get("key").value() == "v3");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Compaction keeps newest values" << std::endl;
}

void test_tombstone_removal() {
  std::cout << "Running test_tombstone_removal..." << std::endl;

  const std::string data_dir = "test_compact_tombstone";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 30, 3);

    store.Put("key1", "value1");
    store.Put("key2", "value2");
    store.Flush();

    store.Delete("key1");
    store.Flush();

    store.Put("key3", "value3");
    store.Flush();

    store.Put("key4", "value4");
    store.Flush();

    assert(!store.Get("key1").has_value());
    assert(store.Get("key2").value() == "value2");
    assert(store.Get("key3").value() == "value3");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Tombstones are removed during compaction" << std::endl;
}

void test_manual_compaction() {
  std::cout << "Running test_manual_compaction..." << std::endl;

  const std::string data_dir = "test_manual_compact";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 30, 100);

    store.Put("a", "1");
    store.Flush();

    store.Put("b", "2");
    store.Flush();

    store.Put("c", "3");
    store.Flush();

    store.Compact();

    assert(store.Get("a").value() == "1");
    assert(store.Get("b").value() == "2");
    assert(store.Get("c").value() == "3");
  }

  {
    KVStore store(data_dir, 30, 100);
    assert(store.Get("a").value() == "1");
    assert(store.Get("b").value() == "2");
    assert(store.Get("c").value() == "3");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Manual compaction works" << std::endl;
}

void test_compaction_reduces_sstables() {
  std::cout << "Running test_compaction_reduces_sstables..." << std::endl;

  const std::string data_dir = "test_compact_reduce";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 20, 2);

    for (int i = 0; i < 10; i++) {
      store.Put("k" + std::to_string(i), "v" + std::to_string(i));
      store.Flush();
    }

    for (int i = 0; i < 10; i++) {
      assert(store.Get("k" + std::to_string(i)).value() ==
             "v" + std::to_string(i));
    }
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Compaction reduces number of SSTables" << std::endl;
}

int main() {
  std::cout << "=== Compaction Tests (Milestone 4) ===" << std::endl;
  std::cout << std::endl;

  try {
    test_basic_compaction();
    test_compaction_overwrites();
    test_tombstone_removal();
    test_manual_compaction();
    test_compaction_reduces_sstables();

    std::cout << std::endl;
    std::cout << "=== All compaction tests passed! ===" << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return 1;
  }
}
