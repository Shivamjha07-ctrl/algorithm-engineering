#pragma once

#include <cstdint>
#include <vector>

namespace algo {

class RLECodec {
public:
    // Byte-safe RLE:
    // Control byte 0..127   -> literal run of (ctrl + 1) bytes
    // Control byte 128..255 -> repeat next byte (ctrl - 128 + 3) times
    static std::vector<uint8_t> compress(const std::vector<uint8_t>& input) {
        std::vector<uint8_t> out;
        size_t n = input.size();
        size_t i = 0;
        while (i < n) {
            size_t run = 1;
            while (i + run < n && input[i + run] == input[i] && run < 130) ++run;
            if (run >= 3) {
                out.push_back(static_cast<uint8_t>(128 + (run - 3)));
                out.push_back(input[i]);
                i += run;
            } else {
                size_t litStart = i;
                size_t litLen = 0;
                while (i < n && litLen < 128) {
                    size_t peek = 1;
                    while (i + peek < n && input[i + peek] == input[i] && peek < 3) ++peek;
                    if (peek >= 3 && litLen > 0) break;
                    ++i;
                    ++litLen;
                }
                out.push_back(static_cast<uint8_t>(litLen - 1));
                for (size_t j = 0; j < litLen; ++j) out.push_back(input[litStart + j]);
            }
        }
        return out;
    }

    static std::vector<uint8_t> decompress(const std::vector<uint8_t>& data) {
        std::vector<uint8_t> out;
        size_t i = 0;
        while (i < data.size()) {
            uint8_t ctrl = data[i++];
            if (ctrl >= 128) {
                size_t count = static_cast<size_t>(ctrl - 128) + 3;
                if (i >= data.size()) break;
                uint8_t val = data[i++];
                out.insert(out.end(), count, val);
            } else {
                size_t count = static_cast<size_t>(ctrl) + 1;
                for (size_t j = 0; j < count && i < data.size(); ++j) {
                    out.push_back(data[i++]);
                }
            }
        }
        return out;
    }
};

} // namespace algo
