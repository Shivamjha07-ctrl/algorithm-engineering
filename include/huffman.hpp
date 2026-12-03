#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <queue>
#include <string>
#include <vector>

namespace algo {

class HuffmanCodec {
public:
    static std::vector<uint8_t> compress(const std::vector<uint8_t>& input) {
        std::vector<uint8_t> out;
        if (input.empty()) return out;

        std::array<uint32_t, 256> freq{};
        for (uint8_t b : input) freq[b]++;

        auto root = buildTree(freq);
        std::array<std::string, 256> codes;
        if (root->isLeaf()) {
            codes[root->symbol] = "0";
        } else {
            buildCodes(root.get(), "", codes);
        }

        // Header: 4-byte original size, 2-byte unique symbol count, then (byte, 4-byte freq) pairs
        uint32_t origSize = static_cast<uint32_t>(input.size());
        appendU32(out, origSize);

        uint16_t uniq = 0;
        for (auto f : freq) if (f > 0) ++uniq;
        out.push_back(static_cast<uint8_t>((uniq >> 8) & 0xFFU));
        out.push_back(static_cast<uint8_t>(uniq & 0xFFU));

        for (int s = 0; s < 256; ++s) {
            if (freq[s] > 0) {
                out.push_back(static_cast<uint8_t>(s));
                appendU32(out, freq[s]);
            }
        }

        uint8_t curByte = 0;
        int bitCount = 0;
        for (uint8_t b : input) {
            for (char bit : codes[b]) {
                curByte = static_cast<uint8_t>((curByte << 1) | (bit == '1' ? 1 : 0));
                if (++bitCount == 8) {
                    out.push_back(curByte);
                    curByte = 0;
                    bitCount = 0;
                }
            }
        }
        if (bitCount > 0) {
            curByte <<= (8 - bitCount);
            out.push_back(curByte);
        }
        return out;
    }

    static std::vector<uint8_t> decompress(const std::vector<uint8_t>& data) {
        std::vector<uint8_t> out;
        if (data.size() < 6) return out;

        size_t idx = 0;
        uint32_t origSize = readU32(data, idx);
        uint16_t uniq = (static_cast<uint16_t>(data[idx]) << 8) | data[idx + 1];
        idx += 2;

        std::array<uint32_t, 256> freq{};
        for (uint16_t k = 0; k < uniq && idx + 5 <= data.size(); ++k) {
            uint8_t sym = data[idx++];
            freq[sym] = readU32(data, idx);
        }

        auto root = buildTree(freq);
        if (!root) return out;
        out.reserve(origSize);

        if (root->isLeaf()) {
            out.assign(origSize, root->symbol);
            return out;
        }

        const Node* cur = root.get();
        for (; idx < data.size() && out.size() < origSize; ++idx) {
            uint8_t byte = data[idx];
            for (int b = 7; b >= 0 && out.size() < origSize; --b) {
                bool bit = ((byte >> b) & 1U) != 0;
                cur = bit ? cur->right.get() : cur->left.get();
                if (cur->isLeaf()) {
                    out.push_back(cur->symbol);
                    cur = root.get();
                }
            }
        }
        return out;
    }

private:
    struct Node {
        uint8_t symbol = 0;
        uint32_t freq = 0;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        bool isLeaf() const { return !left && !right; }
    };

    static void appendU32(std::vector<uint8_t>& out, uint32_t v) {
        out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFU));
        out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFU));
        out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFU));
        out.push_back(static_cast<uint8_t>(v & 0xFFU));
    }

    static uint32_t readU32(const std::vector<uint8_t>& data, size_t& idx) {
        uint32_t v = (static_cast<uint32_t>(data[idx]) << 24) |
                     (static_cast<uint32_t>(data[idx + 1]) << 16) |
                     (static_cast<uint32_t>(data[idx + 2]) << 8) |
                     static_cast<uint32_t>(data[idx + 3]);
        idx += 4;
        return v;
    }

    static std::unique_ptr<Node> buildTree(const std::array<uint32_t, 256>& freq) {
        struct Cmp {
            bool operator()(const Node* a, const Node* b) const {
                if (a->freq != b->freq) return a->freq > b->freq;
                return a->symbol > b->symbol;
            }
        };
        std::priority_queue<Node*, std::vector<Node*>, Cmp> pq;
        for (int s = 0; s < 256; ++s) {
            if (freq[s] > 0) {
                auto* n = new Node();
                n->symbol = static_cast<uint8_t>(s);
                n->freq = freq[s];
                pq.push(n);
            }
        }
        if (pq.empty()) return nullptr;
        while (pq.size() > 1) {
            Node* a = pq.top(); pq.pop();
            Node* b = pq.top(); pq.pop();
            auto* parent = new Node();
            parent->symbol = std::min(a->symbol, b->symbol);
            parent->freq = a->freq + b->freq;
            parent->left.reset(a);
            parent->right.reset(b);
            pq.push(parent);
        }
        return std::unique_ptr<Node>(pq.top());
    }

    static void buildCodes(const Node* node, const std::string& cur, std::array<std::string, 256>& codes) {
        if (!node) return;
        if (node->isLeaf()) {
            codes[node->symbol] = cur;
            return;
        }
        buildCodes(node->left.get(), cur + "0", codes);
        buildCodes(node->right.get(), cur + "1", codes);
    }
};

} // namespace algo
