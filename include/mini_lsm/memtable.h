#pragma once

#include <map>
#include <string>
#include <optional>
#include <vector>

namespace mini_lsm {

class Memtable {
public:
    Memtable() = default;

    // Returns true if the key was inserted/updated.
    void Put(const std::string& key, const std::string& value);

    // Returns the value if found, otherwise nullopt.
    std::optional<std::string> Get(const std::string& key) const;

    // Deletes a key. We use a tombstone (empty value or specific marker) in LSM.
    // For simplicity in this in-memory structure, we can just remove it or mark it.
    // In a real LSM, we insert a tombstone. Here, let's insert an empty string as tombstone
    // or keep it simple and just remove from map if it's strictly in-memory before flush.
    // BUT, for LSM flush to work, we need to know it's deleted.
    // So we will store an empty string or a special value to indicate deletion if we want to support it properly.
    // For this minimal implementation, let's say empty string value means deleted.
    void Delete(const std::string& key);

    // Returns the approximate size in bytes (keys + values).
    size_t Size() const;

    // Clears the memtable.
    void Clear();

    // Returns all key-value pairs (sorted).
    const std::map<std::string, std::string>& GetContents() const;

private:
    std::map<std::string, std::string> table_;
    size_t size_ = 0;
};

} // namespace mini_lsm
