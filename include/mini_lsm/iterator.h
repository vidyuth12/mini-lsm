#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace mini_lsm {

class KVStore;

class Iterator {
public:
  virtual ~Iterator() = default;

  virtual void SeekToFirst() = 0;
  virtual void Next() = 0;
  virtual bool Valid() const = 0;
  virtual std::string Key() const = 0;
  virtual std::string Value() const = 0;
};

class KVStoreIterator : public Iterator {
public:
  explicit KVStoreIterator(const std::map<std::string, std::string> &data);

  void SeekToFirst() override;
  void Next() override;
  bool Valid() const override;
  std::string Key() const override;
  std::string Value() const override;

private:
  std::map<std::string, std::string> data_;
  std::map<std::string, std::string>::const_iterator it_;
};

} // namespace mini_lsm
