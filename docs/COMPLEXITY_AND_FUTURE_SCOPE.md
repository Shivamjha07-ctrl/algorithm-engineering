# Algorithmic Complexity & Future Scope

## Time & Space Complexity Summary
| Component | Build / Encode | Query / Decode | Space |
| :--- | :---: | :---: | :---: |
| **Prefix Trie Autocomplete** | $O(\sum |w|)$ | $O(|p| + k \log k)$ | $O(\Sigma \cdot \text{nodes})$ |
| **KMP Context Autocomplete** | $O(|P|)$ LPS table | $O(|H| + |P|)$ | $O(|H| + |P|)$ |
| **RLE (PackBits-style)** | $O(N)$ | $O(N)$ | $O(1)$ aux |
| **LZ77 Sliding Window** | $O(N \cdot W)$ | $O(N)$ | $O(W)$ window |
| **Canonical Huffman** | $O(N + \Sigma \log \Sigma)$ | $O(N)$ | $O(\Sigma)$ tree |
| **Deflate-Lite (LZ77 + Huffman)** | $O(N \cdot W + \Sigma \log \Sigma)$ | $O(N)$ | $O(W + \Sigma)$ |

## Future Scope
- **Hash-Chain LZ77 Acceleration:** Replace linear window scan with a 3-byte rolling hash table to achieve $O(N)$ average compression speed (matching `zlib` level 6).
- **Asymmetric Numeral Systems (tANS / rANS):** Upgrade entropy coding beyond Huffman's integer-bit limit for Zstandard-class compression ratios.
- **Radix / Patricia Compressed Trie:** Collapse single-child chains to cut autocomplete memory footprint by > 60% on million-word corpora.
