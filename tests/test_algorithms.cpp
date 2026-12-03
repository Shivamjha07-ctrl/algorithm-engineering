#include "huffman.hpp"
#include "kmp_autocomplete.hpp"
#include "lz77.hpp"
#include "prefix_trie.hpp"
#include "rle.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int main() {
    // 1. Prefix Trie
    algo::PrefixTrie trie;
    trie.indexCorpus("apple app application apply banana apple app apple");
    auto res = trie.suggest("app", 3);
    assert(res.size() == 3);
    assert(res[0].first == "apple" && res[0].second == 3);
    assert(res[1].first == "app" && res[1].second == 2);

    // 2. KMP Context Autocomplete
    algo::KMPContextAutocomplete kmp;
    kmp.addHistory("binary search tree binary search algorithm binary search tree");
    auto nextWords = kmp.suggestFromContext("binary search", 2);
    assert(!nextWords.empty());
    assert(nextWords[0].first == "tree" && nextWords[0].second == 2);

    // 3. Lossless compression round-trips (Huffman, LZ77, RLE)
    std::string sample = "AAAAAAABBBBBBBCCCCCCCDDDDDDD_algorithm_engineering_algorithm_engineering_1234567890!";
    std::vector<uint8_t> raw(sample.begin(), sample.end());

    auto hufC = algo::HuffmanCodec::compress(raw);
    assert(algo::HuffmanCodec::decompress(hufC) == raw);

    auto lzC = algo::LZ77Codec::compress(raw);
    assert(algo::LZ77Codec::decompress(lzC) == raw);

    auto rleC = algo::RLECodec::compress(raw);
    assert(algo::RLECodec::decompress(rleC) == raw);
    assert(rleC.size() < raw.size());

    // Single-symbol edge case for Huffman
    std::vector<uint8_t> mono(100, 'Z');
    assert(algo::HuffmanCodec::decompress(algo::HuffmanCodec::compress(mono)) == mono);

    std::cout << "[PASS] All Algorithm Engineering tests (Trie, KMP, Huffman, LZ77, RLE) passed!\n";
    return 0;
}
