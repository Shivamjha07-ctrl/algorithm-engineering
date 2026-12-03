#include "kmp_autocomplete.hpp"
#include "prefix_trie.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: autocomplete_cli <corpus.txt> <prefix_or_context>\n";
        return 1;
    }
    std::ifstream fin(argv[1]);
    if (!fin) {
        std::cerr << "Cannot open corpus file: " << argv[1] << "\n";
        return 1;
    }
    std::ostringstream ss;
    ss << fin.rdbuf();
    std::string corpus = ss.str();
    std::string query = argv[2];

    algo::PrefixTrie trie;
    trie.indexCorpus(corpus);
    std::cout << "=== Prefix Trie Suggestions for '" << query << "' ===\n";
    for (const auto& [w, f] : trie.suggest(query, 5)) {
        std::cout << "  " << w << " (freq=" << f << ")\n";
    }

    algo::KMPContextAutocomplete kmp;
    kmp.addHistory(corpus);
    std::cout << "=== KMP Next-Word Suggestions after '" << query << "' ===\n";
    for (const auto& [w, f] : kmp.suggestFromContext(query, 5)) {
        std::cout << "  " << w << " (count=" << f << ")\n";
    }
    return 0;
}
