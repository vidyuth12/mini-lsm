#include "mini_lsm/kvstore.h"
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace mini_lsm;

void test_iterator_basic() {
  std::cout << "Running test_iterator_basic..." << std::endl;

  const std::string data_dir = "test_iter_basic";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir);
  store.Put("a", "1");
  store.Put("b", "2");
  store.Put("c", "3");

  auto it = store.NewIterator();
  it->SeekToFirst();
  assert(it->Valid());
  assert(it->Key() == "a");
  assert(it->Value() == "1");

  it->Next();
  assert(it->Valid());
  assert(it->Key() == "b");

  it->Next();
  assert(it->Valid());
  assert(it->Key() == "c");

  it->Next();
  assert(!it->Valid());

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Basic iterator works" << std::endl;
}

void test_iterator_with_sstables() {
  std::cout << "Running test_iterator_with_sstables..." << std::endl;

  const std::string data_dir = "test_iter_sst";
  std::filesystem::remove_all(data_dir);

  KVStore store(data_dir, 30);
  store.Put("a", "1");
  store.Put("b", "2");
  store.Flush();

  store.Put("c", "3");
  store.Put("d", "4");

  auto it = store.NewIterator();
  int count = 0;
  for (it->SeekToFirst(); it->Valid(); it->Next()) {
    count++;
  }
  assert(count == 4);

  std::filesystem::remove_all(data_dir);
  std::cout << "  ✓ Iterator with SSTables works" << std::endl;
}

int main() {
  std::cout << "=== Iterator Tests ===" << std::endl;
  std::cout << std::endl;

  try {
    test_iterator_basic();
    test_iterator_with_sstables();

    std::cout << std::endl;
    std::cout << "=== All iterator tests passed! ===" << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return 1;
  }
}
