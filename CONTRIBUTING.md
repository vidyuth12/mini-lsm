# Contributing to Mini-LSM

Thank you for your interest in contributing to Mini-LSM! This is an educational project to demonstrate LSM-tree internals.

## Development Milestones

The project is organized into milestones:

- **Milestone 0**: In-memory KVStore with `std::map` ✅
- **Milestone 1**: Add Memtable with size-based flushing
- **Milestone 2**: Implement Write-Ahead Log (WAL) for durability
- **Milestone 3**: Add SSTable format and persistence
- **Milestone 4**: Implement basic compaction
- **Milestone 5**: Add bloom filters and optimizations

## Getting Started

### Prerequisites
- C++17 compatible compiler (clang++ or g++)
- CMake 3.10 or higher
- VS Code (recommended) with C/C++ extension

### Building
```bash
mkdir build && cd build
cmake ..
make
```

### Running Tests
```bash
cd build
ctest --verbose
# Or run directly:
./tests/test_kvstore
```

### Running the Demo
```bash
./build/mini-lsm
```

## Code Style

- Use C++17 features where appropriate
- Follow the existing naming conventions:
  - Classes: `PascalCase`
  - Functions/methods: `PascalCase`
  - Variables: `snake_case_`
  - Private members: `snake_case_` with trailing underscore
- Keep functions focused and well-documented
- Add unit tests for new functionality

## Pull Request Process

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/your-feature`)
3. Make your changes
4. Ensure all tests pass (`ctest`)
5. Add tests for new functionality
6. Update documentation as needed
7. Commit with clear messages
8. Push to your fork
9. Open a Pull Request

## Testing Guidelines

- Write unit tests for all public APIs
- Tests should be deterministic and isolated
- Use descriptive test names (e.g., `test_put_and_get`)
- Test edge cases (empty strings, large values, etc.)

## Questions?

Feel free to open an issue for:
- Bug reports
- Feature requests
- Questions about implementation
- Documentation improvements

## License

By contributing, you agree that your contributions will be licensed under the same license as the project.
