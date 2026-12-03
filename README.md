# Algorithm Engineering — Autocomplete & Lossless Compression Suite

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![CI](https://img.shields.io/badge/CI-GitHub%20Actions-2088FF.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

A production-structured C++17 engineering suite implementing **string indexing, context-aware autocomplete, and lossless compression codecs**—including a **DEFLATE-inspired LZ77 + Huffman chained pipeline**—authored by **Shivam Kumar Jha** (`Shivamjha07-ctrl`).

## Measured Compression & Latency Benchmarks (`make bench`)

| Dataset | Raw Size | RLE | LZ77 | Huffman | **Deflate-Lite (LZ77+Huff)** |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Telemetry (Run-Heavy)** | 14,800 B | 62.2% | 21.4% | 33.6% | **14.6%** |
| **English Prose** | 11,640 B | 100.8% | 22.6% | 53.4% | **17.0%** |
| **DNA Motifs** | 10,800 B | 80.6% | 21.4% | 25.2% | **14.5%** |

- **Prefix Trie Autocomplete Latency:** `0.09 µs/query` (averaged over 10,000 queries)
- **Integrity:** 100% bit-exact lossless round-trip verified across all codecs in `tests/test_algorithms.cpp`

## Build, Test & Benchmark
```bash
make all && make test && make bench
```

## Documentation & Future Scope
See [`docs/COMPLEXITY_AND_FUTURE_SCOPE.md`](docs/COMPLEXITY_AND_FUTURE_SCOPE.md) for asymptotic proofs and the roadmap toward hash-chain LZ77, tANS entropy coding, and Patricia/Radix tries.

## Author
**Shivam Kumar Jha** — B.Tech. ECE, Birla Institute of Technology, Mesra  
GitHub: [@Shivamjha07-ctrl](https://github.com/Shivamjha07-ctrl) | Email: `jhas5984@gmail.com`
