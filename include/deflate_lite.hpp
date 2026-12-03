#pragma once

#include "huffman.hpp"
#include "lz77.hpp"
#include <cstdint>
#include <vector>

namespace algo {

// DEFLATE-inspired chained lossless codec: LZ77 deduplication followed by Huffman entropy coding
class DeflateLiteCodec {
public:
    static std::vector<uint8_t> compress(const std::vector<uint8_t>& input) {
        auto lz = LZ77Codec::compress(input);
        return HuffmanCodec::compress(lz);
    }

    static std::vector<uint8_t> decompress(const std::vector<uint8_t>& data) {
        auto lz = HuffmanCodec::decompress(data);
        return LZ77Codec::decompress(lz);
    }
};

} // namespace algo
