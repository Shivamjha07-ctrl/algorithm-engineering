cmake_minimum_required(VERSION 3.14)
project(algorithm_engineering LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
add_executable(autocomplete_cli src/autocomplete_cli.cpp)
add_executable(compress_cli src/compress_cli.cpp)

enable_testing()
add_executable(test_algorithms tests/test_algorithms.cpp)
add_test(NAME AlgorithmTests COMMAND test_algorithms)
