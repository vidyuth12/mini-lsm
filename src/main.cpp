#include "mini_lsm/kvstore.h"
#include <iostream>

int main() {
  std::cout << "Mini-LSM Key-Value Store (Milestone 2)" << std::endl;
  std::cout << "Memtable with SSTable persistence" << std::endl;
  std::cout << std::endl;

  mini_lsm::KVStore store("demo_data", 100);

  std::cout << "Writing 10 keys (threshold: 100 bytes)..." << std::endl;
  for (int i = 0; i < 10; i++) {
    store.Put("key" + std::to_string(i), "value" + std::to_string(i));
  }

  std::cout << "Memtable flushed to SSTable automatically!" << std::endl;
  std::cout << std::endl;

  std::cout << "Reading back:" << std::endl;
  for (int i = 0; i < 10; i++) {
    auto val = store.Get("key" + std::to_string(i));
    std::cout << "key" << i << ": " << val.value_or("(not found)") << std::endl;
  }

  std::cout << "\nRestart to see data recovered from SSTables!" << std::endl;

  return 0;
}
