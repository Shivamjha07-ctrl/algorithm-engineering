CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude

.PHONY: all test bench clean

all: bin/autocomplete_cli bin/compress_cli bin/benchmark_suite

bin/autocomplete_cli: src/autocomplete_cli.cpp include/prefix_trie.hpp include/kmp_autocomplete.hpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/autocomplete_cli.cpp -o bin/autocomplete_cli

bin/compress_cli: src/compress_cli.cpp include/lz77.hpp include/huffman.hpp include/rle.hpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/compress_cli.cpp -o bin/compress_cli

bin/benchmark_suite: src/benchmark_suite.cpp include/*.hpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/benchmark_suite.cpp -o bin/benchmark_suite

test: bin/test_algorithms
	./bin/test_algorithms

bench: bin/benchmark_suite
	./bin/benchmark_suite

bin/test_algorithms: tests/test_algorithms.cpp include/*.hpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) tests/test_algorithms.cpp -o bin/test_algorithms

clean:
	rm -rf bin build
