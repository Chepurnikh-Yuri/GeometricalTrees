cmake_minimum_required(VERSION 3.10)
project(geometrical_trees)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(geometrical_trees INTERFACE)

target_include_directories(geometrical_trees INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# gtest
add_subdirectory(third_party/googletest)

# test
enable_testing()

add_executable(geometrical_trees_test test/test.cpp)

target_link_libraries(
    geometrical_trees_test
    PRIVATE
    geometrical_trees
    gtest
    gtest_main
)

add_test(NAME geometrical_trees_test COMMAND geometrical_trees_test)