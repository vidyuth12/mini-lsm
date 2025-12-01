#include "mini_lsm/kvstore.h"
#include <filesystem>
#include <iostream>

int main() {
  std::cout << "Testing basic flush..." << std::endl;

  const std::string data_dir = "test_debug_compact";
  std::filesystem::remove_all(data_dir);

  mini_lsm::KVStore store(data_dir, 30, 10);

  std::cout << "Putting a..." << std::endl;
  store.Put("a", "1");

  std::cout << "Flushing..." << std::endl;
  store.Flush();

  std::cout << "Getting a..." << std::endl;
  auto val = store.Get("a");
  std::cout << "Got: " << (val.has_value() ? val.value() : "NOT_FOUND")
            << std::endl;

  std::filesystem::remove_all(data_dir);
  std::cout << "Done!" << std::endl;
  return 0;
}
