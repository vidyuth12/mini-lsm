#include "mini_lsm/iterator.h"

namespace mini_lsm {

KVStoreIterator::KVStoreIterator(const std::map<std::string, std::string> &data)
    : data_(data) {
  SeekToFirst();
}

void KVStoreIterator::SeekToFirst() { it_ = data_.begin(); }

void KVStoreIterator::Next() {
  if (it_ != data_.end()) {
    ++it_;
  }
}

bool KVStoreIterator::Valid() const { return it_ != data_.end(); }

std::string KVStoreIterator::Key() const { return it_->first; }

std::string KVStoreIterator::Value() const { return it_->second; }

} // namespace mini_lsm
