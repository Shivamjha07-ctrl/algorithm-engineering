#include "huffman.hpp"
#include "lz77.hpp"
#include "rle.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: compress_cli <input_file>\n";
        return 1;
    }
    std::ifstream fin(argv[1], std::ios::binary);
    if (!fin) {
        std::cerr << "Cannot open input file: " << argv[1] << "\n";
        return 1;
    }
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());

    auto huf = algo::HuffmanCodec::compress(data);
    auto lz  = algo::LZ77Codec::compress(data);
    auto rle = algo::RLECodec::compress(data);

    bool okHuf = (algo::HuffmanCodec::decompress(huf) == data);
    bool okLz  = (algo::LZ77Codec::decompress(lz) == data);
    bool okRle = (algo::RLECodec::decompress(rle) == data);

    auto ratio = [&](size_t comp) {
        return data.empty() ? 0.0 : (100.0 * static_cast<double>(comp) / static_cast<double>(data.size()));
    };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Original size : " << data.size() << " bytes\n";
    std::cout << "Huffman       : " << huf.size() << " bytes (" << ratio(huf.size()) << "%) lossless=" << (okHuf ? "OK" : "FAIL") << "\n";
    std::cout << "LZ77          : " << lz.size()  << " bytes (" << ratio(lz.size())  << "%) lossless=" << (okLz  ? "OK" : "FAIL") << "\n";
    std::cout << "RLE           : " << rle.size() << " bytes (" << ratio(rle.size()) << "%) lossless=" << (okRle ? "OK" : "FAIL") << "\n";
    return (okHuf && okLz && okRle) ? 0 : 2;
}
