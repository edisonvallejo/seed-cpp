cmake_minimum_required(VERSION 3.21)

project(seed
  VERSION 0.1.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
  set(_warnings /W4)
else()
  set(_warnings -Wall -Wextra -Wpedantic)
endif()

# Switch INTERFACE -> STATIC (and INTERFACE -> PUBLIC below) when adding .cpp sources.
add_library(seed_core INTERFACE)

target_include_directories(seed_core
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_compile_features(seed_core INTERFACE cxx_std_20)

option(SEED_BUILD_TESTS "Build GoogleTest unit tests" ON)
option(SEED_USE_SYSTEM_GTEST "Prefer pre-installed/package-manager GTest via find_package" OFF)

if(SEED_BUILD_TESTS)
  enable_testing()

  # Resolve GTest via find_package when requested/toolchain-provided; else fetch pinned source.
  if(SEED_USE_SYSTEM_GTEST OR DEFINED CMAKE_TOOLCHAIN_FILE)
    find_package(GTest QUIET)
  endif()
  if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
      googletest
      URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
      DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
  endif()

  include(GoogleTest)

  add_executable(seed_tests
    tests/test_ring_buffer.cpp
  )

  target_link_libraries(seed_tests
    PRIVATE
      seed_core
      GTest::gtest_main
  )
  target_compile_options(seed_tests PRIVATE ${_warnings})

  gtest_discover_tests(seed_tests)
endif()
