#include "mini_lsm/memtable.h"

namespace mini_lsm {

void Memtable::Put(const std::string &key, const std::string &value) {
  // TODO: Implement Put
}

std::optional<std::string> Memtable::Get(const std::string &key) const {
  // TODO: Implement Get
  return std::nullopt;
}

void Memtable::Delete(const std::string &key) {
  // TODO: Implement Delete
}

size_t Memtable::Size() const {
  // TODO: Implement Size
  return 0;
}

void Memtable::Clear() {
  // TODO: Implement Clear
}

const std::map<std::string, std::string> &Memtable::GetContents() const {
  // TODO: Return contents
  static std::map<std::string, std::string> empty;
  return empty;
}

} // namespace mini_lsm
