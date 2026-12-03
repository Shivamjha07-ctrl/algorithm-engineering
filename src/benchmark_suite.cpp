#include "deflate_lite.hpp"
#include "huffman.hpp"
#include "kmp_autocomplete.hpp"
#include "lz77.hpp"
#include "prefix_trie.hpp"
#include "rle.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static std::vector<uint8_t> toBytes(const std::string& s) {
    return std::vector<uint8_t>(s.begin(), s.end());
}

int main() {
    // Construct 3 realistic benchmark workloads
    std::string telemetry;
    for (int i = 0; i < 400; ++i) telemetry += "0000000000SENSOR_OK_25.4C_0000000000\n";

    std::string prose;
    for (int i = 0; i < 120; ++i) {
        prose += "algorithm engineering combines theoretical computer science with cache-aware C++ systems design. ";
    }

    std::string dna;
    const char* motif = "ACGTACGTAAAACCCCGGGGTTTTACGTACGTACGT";
    for (int i = 0; i < 300; ++i) dna += motif;

    struct Dataset { std::string name; std::vector<uint8_t> data; };
    std::vector<Dataset> datasets = {
        {"Telemetry (Run-Heavy)", toBytes(telemetry)},
        {"English Prose",         toBytes(prose)},
        {"DNA Motifs",            toBytes(dna)},
    };

    std::cout << std::left << std::setw(24) << "Dataset"
              << std::right << std::setw(8) << "Raw(B)"
              << std::setw(10) << "RLE(%)"
              << std::setw(10) << "LZ77(%)"
              << std::setw(10) << "Huff(%)"
              << std::setw(12) << "Deflate(%)" << "\n";
    std::cout << std::string(74, '-') << "\n";

    std::cout << std::fixed << std::setprecision(1);
    for (const auto& ds : datasets) {
        auto rle = algo::RLECodec::compress(ds.data);
        auto lz  = algo::LZ77Codec::compress(ds.data);
        auto huf = algo::HuffmanCodec::compress(ds.data);
        auto def = algo::DeflateLiteCodec::compress(ds.data);

        // Verify exact lossless round-trip
        if (algo::DeflateLiteCodec::decompress(def) != ds.data) return 2;

        double raw = static_cast<double>(ds.data.size());
        std::cout << std::left << std::setw(24) << ds.name
                  << std::right << std::setw(8) << ds.data.size()
                  << std::setw(10) << (100.0 * rle.size() / raw)
                  << std::setw(10) << (100.0 * lz.size() / raw)
                  << std::setw(10) << (100.0 * huf.size() / raw)
                  << std::setw(12) << (100.0 * def.size() / raw) << "\n";
    }

    // Autocomplete latency benchmark (10,000 queries)
    algo::PrefixTrie trie;
    trie.indexCorpus(prose);
    auto t0 = std::chrono::steady_clock::now();
    size_t totalHits = 0;
    for (int i = 0; i < 10000; ++i) totalHits += trie.suggest("alg", 5).size();
    auto t1 = std::chrono::steady_clock::now();
    double usPerQuery = std::chrono::duration<double, std::micro>(t1 - t0).count() / 10000.0;
    std::cout << "\nPrefix Trie avg query latency: " << std::setprecision(2) << usPerQuery
              << " us/query (hits=" << totalHits << ")\n";
    return 0;
}
