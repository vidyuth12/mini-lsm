#pragma once

#include <fstream>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace mini_lsm {

class SSTableWriter {
public:
  explicit SSTableWriter(const std::string &filename);
  ~SSTableWriter();

  void Write(const std::map<std::string, std::string> &data);

private:
  std::string filename_;
  std::string temp_filename_;
};

class SSTableReader {
public:
  explicit SSTableReader(const std::string &filename);
  ~SSTableReader();

  std::optional<std::string> Get(const std::string &key);

private:
  struct IndexEntry {
    std::string key;
    uint64_t offset;
  };

  std::string filename_;
  std::ifstream file_;
  std::vector<IndexEntry> index_;
  uint64_t data_end_offset_;

  void LoadIndex();
  std::optional<std::string> ScanBlock(uint64_t start, uint64_t end,
                                       const std::string &key);
};

} // namespace mini_lsm
