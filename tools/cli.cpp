#include "mini_lsm/kvstore.h"
#include <iostream>
#include <sstream>
#include <string>

using namespace mini_lsm;

void print_help() {
  std::cout << "Mini-LSM CLI\n"
            << "Commands:\n"
            << "  put <key> <value>  - Insert or update a key\n"
            << "  get <key>          - Retrieve a value\n"
            << "  delete <key>       - Delete a key\n"
            << "  scan               - Iterate all keys\n"
            << "  flush              - Force flush memtable\n"
            << "  compact            - Force compaction\n"
            << "  metrics            - Show database metrics\n"
            << "  help               - Show this help\n"
            << "  quit               - Exit\n";
}

int main(int argc, char *argv[]) {
  std::string data_dir = "cli_data";
  if (argc > 1) {
    data_dir = argv[1];
  }

  std::cout << "Opening database at: " << data_dir << std::endl;
  KVStore store(data_dir);

  print_help();
  std::cout << std::endl;

  std::string line;
  while (true) {
    std::cout << "mini-lsm> ";
    if (!std::getline(std::cin, line))
      break;

    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    if (cmd == "quit" || cmd == "exit") {
      break;
    } else if (cmd == "help") {
      print_help();
    } else if (cmd == "put") {
      std::string key, value;
      iss >> key >> value;
      if (key.empty()) {
        std::cout << "Usage: put <key> <value>\n";
      } else {
        store.Put(key, value);
        std::cout << "OK\n";
      }
    } else if (cmd == "get") {
      std::string key;
      iss >> key;
      if (key.empty()) {
        std::cout << "Usage: get <key>\n";
      } else {
        auto result = store.Get(key);
        if (result.has_value()) {
          std::cout << result.value() << "\n";
        } else {
          std::cout << "(nil)\n";
        }
      }
    } else if (cmd == "delete") {
      std::string key;
      iss >> key;
      if (key.empty()) {
        std::cout << "Usage: delete <key>\n";
      } else {
        store.Delete(key);
        std::cout << "OK\n";
      }
    } else if (cmd == "scan") {
      auto it = store.NewIterator();
      int count = 0;
      for (it->SeekToFirst(); it->Valid(); it->Next()) {
        std::cout << it->Key() << " => " << it->Value() << "\n";
        count++;
      }
      std::cout << "(" << count << " keys)\n";
    } else if (cmd == "flush") {
      store.Flush();
      std::cout << "Flushed\n";
    } else if (cmd == "compact") {
      store.Compact();
      std::cout << "Compacted\n";
    } else if (cmd == "metrics") {
      std::cout << store.GetMetrics().ToString() << "\n";
    } else if (!cmd.empty()) {
      std::cout << "Unknown command. Type 'help' for commands.\n";
    }
  }

  std::cout << "Goodbye!\n";
  return 0;
}
