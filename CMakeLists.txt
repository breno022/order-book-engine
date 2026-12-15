cmake_minimum_required(VERSION 3.25)
project(order_book_engine VERSION 0.1.0 LANGUAGES CXX)

# ---- Language settings -------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # fail instead of silently falling back to C++17
set(CMAKE_CXX_EXTENSIONS OFF)         # -std=c++20, not -std=gnu++20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # compile_commands.json for clangd

# ---- Sanitizers (turned on by the "asan" preset) -----------------------------
# Applied to every target, GoogleTest included: ASan works best when all code
# in the process is instrumented.
option(ORDERBOOK_SANITIZE "Build with AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
if(ORDERBOOK_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
  add_link_options(-fsanitize=address,undefined)
endif()

# ---- Warnings, for our own code only -----------------------------------------
# An INTERFACE library carries no code, only usage requirements. Linking it
# PRIVATE into a target adds these flags to that target alone, so third-party
# code (GoogleTest) is not built with -Werror.
add_library(orderbook_warnings INTERFACE)
target_compile_options(orderbook_warnings INTERFACE -Wall -Wextra -Wpedantic -Werror)

# ---- The order book library --------------------------------------------------
# Header-only placeholder until the first .cpp exists. Then switch to:
#   add_library(orderbook STATIC src/order_book.cpp)
#   target_include_directories(orderbook PUBLIC ${PROJECT_SOURCE_DIR}/include)
#   target_link_libraries(orderbook PRIVATE orderbook_warnings)
add_library(orderbook INTERFACE)
target_include_directories(orderbook INTERFACE ${PROJECT_SOURCE_DIR}/include)

# ---- Tests -------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
  URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  SYSTEM  # treat GoogleTest headers as system headers: no warnings from them
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_subdirectory(tests)
