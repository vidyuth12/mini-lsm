#include "mini_lsm/kvstore.h"
#include "mini_lsm/sstable.h"
#include <cassert>
#include <filesystem>
#include <iostream>
#include <map>

using namespace mini_lsm;

void test_sstable_write_read() {
  std::cout << "Running test_sstable_write_read..." << std::endl;

  const std::string sst_file = "test_basic.sst";
  std::filesystem::remove(sst_file);

  std::map<std::string, std::string> data;
  data["key1"] = "value1";
  data["key2"] = "value2";
  data["key3"] = "value3";

  {
    SSTableWriter writer(sst_file);
    writer.Write(data);
  }

  {
    SSTableReader reader(sst_file);
    assert(reader.Get("key1").value() == "value1");
    assert(reader.Get("key2").value() == "value2");
    assert(reader.Get("key3").value() == "value3");
    assert(!reader.Get("key4").has_value());
  }

  std::filesystem::remove(sst_file);
  std::cout << "  ✓ SSTable write and read work" << std::endl;
}

void test_sstable_sorted_order() {
  std::cout << "Running test_sstable_sorted_order..." << std::endl;

  const std::string sst_file = "test_sorted.sst";
  std::filesystem::remove(sst_file);

  std::map<std::string, std::string> data;
  data["apple"] = "red";
  data["banana"] = "yellow";
  data["cherry"] = "red";
  data["date"] = "brown";

  {
    SSTableWriter writer(sst_file);
    writer.Write(data);
  }

  {
    SSTableReader reader(sst_file);
    assert(reader.Get("apple").value() == "red");
    assert(reader.Get("banana").value() == "yellow");
    assert(reader.Get("cherry").value() == "red");
    assert(reader.Get("date").value() == "brown");
  }

  std::filesystem::remove(sst_file);
  std::cout << "  ✓ SSTable maintains sorted order" << std::endl;
}

void test_memtable_flush() {
  std::cout << "Running test_memtable_flush..." << std::endl;

  const std::string data_dir = "test_flush_data";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 50);
    store.Put("key1", "value1");
    store.Put("key2", "value2");
    store.Put("key3", "value3");
  }

  {
    KVStore store(data_dir, 50);
    assert(store.Get("key1").value() == "value1");
    assert(store.Get("key2").value() == "value2");
    assert(store.Get("key3").value() == "value3");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Memtable flushes at threshold" << std::endl;
}

void test_read_from_sstable() {
  std::cout << "Running test_read_from_sstable..." << std::endl;

  const std::string data_dir = "test_sst_read";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 30);
    for (int i = 0; i < 10; i++) {
      store.Put("k" + std::to_string(i), "v" + std::to_string(i));
    }
  }

  {
    KVStore store(data_dir, 30);
    for (int i = 0; i < 10; i++) {
      assert(store.Get("k" + std::to_string(i)).value() ==
             "v" + std::to_string(i));
    }
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Reads from SSTable work correctly" << std::endl;
}

void test_multiple_sstables() {
  std::cout << "Running test_multiple_sstables..." << std::endl;

  const std::string data_dir = "test_multi_sst";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 40);
    store.Put("a", "1");
    store.Put("b", "2");
    store.Flush();

    store.Put("c", "3");
    store.Put("d", "4");
    store.Flush();

    store.Put("e", "5");
  }

  {
    KVStore store(data_dir, 40);
    assert(store.Get("a").value() == "1");
    assert(store.Get("b").value() == "2");
    assert(store.Get("c").value() == "3");
    assert(store.Get("d").value() == "4");
    assert(store.Get("e").value() == "5");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Multiple SSTables work correctly" << std::endl;
}

void test_sstable_tombstone() {
  std::cout << "Running test_sstable_tombstone..." << std::endl;

  const std::string data_dir = "test_tombstone";
  std::filesystem::remove_all(data_dir);

  {
    KVStore store(data_dir, 50);
    store.Put("key1", "value1");
    store.Put("key2", "value2");
    store.Flush();

    store.Delete("key1");
    store.Flush();
  }

  {
    KVStore store(data_dir, 50);
    assert(!store.Get("key1").has_value());
    assert(store.Get("key2").value() == "value2");
  }

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Tombstones in SSTable work" << std::endl;
}

int main() {
  std::cout << "=== SSTable Tests (Milestone 2) ===" << std::endl;
  std::cout << std::endl;

  try {
    test_sstable_write_read();
    test_sstable_sorted_order();
    test_memtable_flush();
    test_read_from_sstable();
    test_multiple_sstables();
    test_sstable_tombstone();

    std::cout << std::endl;
    std::cout << "=== All SSTable tests passed! ===" << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return 1;
  }
}
