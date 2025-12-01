#include "mini_lsm/kvstore.h"
#include <filesystem>
#include <iostream>

int main() {
  std::cout << "Test: Creating store with max_sstables=3..." << std::endl;

  const std::string data_dir = "test_hang";
  std::filesystem::remove_all(data_dir);

  mini_lsm::KVStore store(data_dir, 30, 3);

  std::cout << "Flush 1..." << std::endl;
  store.Put("a", "1");
  store.Put("b", "2");
  store.Flush();

  std::cout << "Flush 2..." << std::endl;
  store.Put("c", "3");
  store.Put("d", "4");
  store.Flush();

  std::cout << "Flush 3..." << std::endl;
  store.Put("e", "5");
  store.Put("f", "6");
  store.Flush();

  std::cout << "Flush 4 (should trigger compaction)..." << std::endl;
  store.Put("g", "7");
  store.Flush();

  std::cout << "Getting values..." << std::endl;
  std::cout << "a=" << store.Get("a").value() << std::endl;
  std::cout << "g=" << store.Get("g").value() << std::endl;

  std::filesystem::remove_all(data_dir);
  std::cout << "Done!" << std::endl;
  return 0;
}
