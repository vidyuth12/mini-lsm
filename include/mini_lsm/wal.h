#pragma once

#include <fstream>
#include <string>

namespace mini_lsm {

class WAL {
public:
  explicit WAL(const std::string &filename);
  ~WAL();

  void Append(const std::string &key, const std::string &value);

  template <typename Func> void Replay(Func callback);

  void Clear();

private:
  std::string filename_;
  std::ofstream file_;
};

template <typename Func> void WAL::Replay(Func callback) {
  std::ifstream replay_file(filename_, std::ios::binary);
  if (!replay_file.is_open())
    return;

  while (replay_file.peek() != EOF) {
    uint32_t key_len;
    if (!replay_file.read(reinterpret_cast<char *>(&key_len), sizeof(key_len)))
      break;

    std::string key(key_len, '\0');
    replay_file.read(&key[0], key_len);

    uint32_t val_len;
    replay_file.read(reinterpret_cast<char *>(&val_len), sizeof(val_len));

    std::string value(val_len, '\0');
    replay_file.read(&value[0], val_len);

    callback(key, value);
  }
}

} // namespace mini_lsm
