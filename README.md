# order-book-engine

A C++20 limit order book and matching engine. Work in progress.

## Build and test

Requires CMake ≥ 3.25, Ninja and a C++20 compiler (Clang or GCC).

```sh
cmake --workflow --preset debug     # configure + build + test, Debug
cmake --workflow --preset release   # optimized build
cmake --workflow --preset asan      # Debug with AddressSanitizer + UBSan
```
