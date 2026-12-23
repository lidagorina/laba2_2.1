cmake_minimum_required(VERSION 3.14)
project(dbms CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# set(CMAKE_CXX_CLANG_TIDY "clang-tidy")

# Покрытие: cmake -S . -B build -DCOVERAGE=ON
option(COVERAGE "Собрать с покрытием (gcov)" OFF)
if(COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

enable_testing()

# Библиотека с кодом (чтобы её могли линковать) 
add_library(dbms_core STATIC
    core/array.cpp
    core/flist.cpp
    core/dlist.cpp
    core/stack.cpp
    core/queue.cpp
    core/tree.cpp
    core/hash.cpp
    core/storage.cpp
)
target_include_directories(dbms_core PUBLIC core)
target_compile_options(dbms_core PRIVATE -Wall -Wextra)

# --- Основная программа ---
add_executable(dbms UI/main.cpp)
target_link_libraries(dbms PRIVATE dbms_core)
target_compile_options(dbms PRIVATE -Wall -Wextra)

# Boost.Test
find_package(Boost REQUIRED COMPONENTS unit_test_framework)

add_executable(boost_tests
    tests/boost/test_common.cpp
    tests/boost/test_array.cpp
    tests/boost/test_flist.cpp
    tests/boost/test_dlist.cpp
    tests/boost/test_stack.cpp
    tests/boost/test_queue.cpp
    tests/boost/test_hash.cpp
    tests/boost/test_tree.cpp
    tests/boost/test_storage.cpp
    tests/boost/test_main.cpp
)
target_link_libraries(boost_tests PRIVATE dbms_core Boost::unit_test_framework)
target_include_directories(boost_tests PRIVATE ${Boost_INCLUDE_DIRS})
target_compile_options(boost_tests PRIVATE -Wall -Wextra)

add_test(NAME BoostTests COMMAND boost_tests)

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(gtest_tests
    tests/gtest/test_common.cpp
    tests/gtest/test_array.cpp
    tests/gtest/test_flist.cpp
    tests/gtest/test_dlist.cpp
    tests/gtest/test_stack.cpp
    tests/gtest/test_queue.cpp
    tests/gtest/test_hash.cpp
    tests/gtest/test_tree.cpp
    tests/gtest/test_storage.cpp
)
target_link_libraries(gtest_tests PRIVATE dbms_core GTest::gtest_main)
target_compile_options(gtest_tests PRIVATE -Wall -Wextra)

include(GoogleTest)
gtest_discover_tests(gtest_tests)

# Catch2 (тесты + benchmark)
find_package(Catch2 3 REQUIRED)

add_executable(catch_tests
    tests/catch/test_common.cpp
    tests/catch/test_array.cpp
    tests/catch/test_flist.cpp
    tests/catch/test_dlist.cpp
    tests/catch/test_stack.cpp
    tests/catch/test_queue.cpp
    tests/catch/test_hash.cpp
    tests/catch/test_tree.cpp
    tests/catch/test_storage.cpp
    tests/catch/test_benchmark.cpp
)
target_link_libraries(catch_tests PRIVATE dbms_core Catch2::Catch2WithMain)
target_compile_options(catch_tests PRIVATE -Wall -Wextra)

include(Catch)
catch_discover_tests(catch_tests)
