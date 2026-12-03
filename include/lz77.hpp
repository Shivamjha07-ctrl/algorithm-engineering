#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

namespace algo {

struct LZ77Token {
    uint16_t offset = 0;
    uint8_t length = 0;
    uint8_t nextByte = 0;
    bool hasNext = false;
};

class LZ77Codec {
public:
    static std::vector<uint8_t> compress(const std::vector<uint8_t>& input,
                                         size_t windowSize = 4095,
                                         size_t lookaheadSize = 18) {
        std::vector<uint8_t> out;
        size_t n = input.size();
        size_t pos = 0;
        while (pos < n) {
            size_t bestLen = 0;
            size_t bestOff = 0;
            size_t start = (pos > windowSize) ? (pos - windowSize) : 0;
            size_t maxLen = std::min(lookaheadSize, n - pos);

            for (size_t j = start; j < pos; ++j) {
                size_t len = 0;
                while (len < maxLen && input[j + len] == input[pos + len]) ++len;
                if (len > bestLen) {
                    bestLen = len;
                    bestOff = pos - j;
                }
            }

            bool hasNext = (pos + bestLen < n);
            uint8_t nextB = hasNext ? input[pos + bestLen] : 0;
            uint16_t off16 = static_cast<uint16_t>(bestOff);
            uint8_t lenFlag = static_cast<uint8_t>((bestLen & 0x7FU) | (hasNext ? 0x80U : 0x00U));

            out.push_back(static_cast<uint8_t>((off16 >> 8) & 0xFFU));
            out.push_back(static_cast<uint8_t>(off16 & 0xFFU));
            out.push_back(lenFlag);
            if (hasNext) out.push_back(nextB);

            pos += bestLen + (hasNext ? 1 : 0);
        }
        return out;
    }

    static std::vector<uint8_t> decompress(const std::vector<uint8_t>& data) {
        std::vector<uint8_t> out;
        size_t i = 0;
        while (i + 2 < data.size()) {
            uint16_t off = (static_cast<uint16_t>(data[i]) << 8) | data[i + 1];
            uint8_t lenFlag = data[i + 2];
            i += 3;
            bool hasNext = (lenFlag & 0x80U) != 0;
            size_t len = lenFlag & 0x7FU;

            if (len > 0 && off > 0 && off <= out.size()) {
                size_t start = out.size() - off;
                for (size_t k = 0; k < len; ++k) out.push_back(out[start + k]);
            }
            if (hasNext && i < data.size()) {
                out.push_back(data[i++]);
            }
        }
        return out;
    }
};

} // namespace algo
