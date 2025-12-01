#include "mini_lsm/wal.h"

namespace mini_lsm {

WAL::WAL(const std::string &filename) : filename_(filename) {
  file_.open(filename, std::ios::out | std::ios::app | std::ios::binary);
  if (!file_.is_open()) {
    std::ofstream create_file(filename, std::ios::out | std::ios::binary);
    create_file.close();
    file_.open(filename, std::ios::out | std::ios::app | std::ios::binary);
  }
}

WAL::~WAL() {
  if (file_.is_open()) {
    file_.close();
  }
}

void WAL::Append(const std::string &key, const std::string &value) {
  if (!file_.is_open())
    return;

  uint32_t key_len = key.size();
  uint32_t val_len = value.size();

  file_.write(reinterpret_cast<const char *>(&key_len), sizeof(key_len));
  file_.write(key.data(), key_len);
  file_.write(reinterpret_cast<const char *>(&val_len), sizeof(val_len));
  file_.write(value.data(), val_len);
  file_.flush();
}

void WAL::Clear() {
  if (file_.is_open()) {
    file_.close();
  }
  std::ofstream truncate_file(filename_, std::ios::out | std::ios::trunc |
                                             std::ios::binary);
  truncate_file.close();
  file_.open(filename_, std::ios::out | std::ios::app | std::ios::binary);
}

} // namespace mini_lsm
