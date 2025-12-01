cmake_minimum_required(VERSION 3.10)

# Test executable for KVStore
add_executable(test_kvstore test_kvstore.cpp)
target_link_libraries(test_kvstore mini-lsm-lib)
target_include_directories(test_kvstore PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Enable testing
enable_testing()
add_test(NAME KVStoreTests COMMAND test_kvstore)

# WAL tests
add_executable(test_wal test_wal.cpp)
target_link_libraries(test_wal mini-lsm-lib)
target_include_directories(test_wal PRIVATE ${CMAKE_SOURCE_DIR}/include)
add_test(NAME WALTests COMMAND test_wal)

# SSTable tests
add_executable(test_sstable test_sstable.cpp)
target_link_libraries(test_sstable mini-lsm-lib)
target_include_directories(test_sstable PRIVATE ${CMAKE_SOURCE_DIR}/include)
add_test(NAME SSTableTests COMMAND test_sstable)

# Milestone 3 tests
add_executable(test_milestone3 test_milestone3.cpp)
target_link_libraries(test_milestone3 mini-lsm-lib)
target_include_directories(test_milestone3 PRIVATE ${CMAKE_SOURCE_DIR}/include)
add_test(NAME Milestone3Tests COMMAND test_milestone3)

# Compaction tests
add_executable(test_compaction test_compaction.cpp)
target_link_libraries(test_compaction mini-lsm-lib)
target_include_directories(test_compaction PRIVATE ${CMAKE_SOURCE_DIR}/include)
add_test(NAME CompactionTests COMMAND test_compaction)

# Iterator tests
add_executable(test_iterator test_iterator.cpp)
target_link_libraries(test_iterator mini-lsm-lib)
target_include_directories(test_iterator PRIVATE ${CMAKE_SOURCE_DIR}/include)
add_test(NAME IteratorTests COMMAND test_iterator)
