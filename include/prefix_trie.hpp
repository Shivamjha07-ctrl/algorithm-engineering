#pragma once

#include <algorithm>
#include <cctype>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace algo {

class PrefixTrie {
public:
    PrefixTrie() : root_(std::make_unique<Node>()) {}

    void insert(const std::string& rawWord, int weight = 1) {
        std::string w = normalize(rawWord);
        if (w.empty()) return;
        Node* cur = root_.get();
        for (char c : w) {
            auto& nxt = cur->children[c];
            if (!nxt) nxt = std::make_unique<Node>();
            cur = nxt.get();
        }
        cur->isWord = true;
        cur->frequency += weight;
    }

    void indexCorpus(const std::string& corpus) {
        std::istringstream iss(corpus);
        std::string tok;
        while (iss >> tok) insert(tok, 1);
    }

    std::vector<std::pair<std::string, int>> suggest(const std::string& rawPrefix, size_t k = 5) const {
        std::string prefix = normalize(rawPrefix);
        const Node* cur = root_.get();
        for (char c : prefix) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) return {};
            cur = it->second.get();
        }
        std::vector<std::pair<std::string, int>> results;
        std::string buf = prefix;
        dfs(cur, buf, results);
        std::sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
        if (results.size() > k) results.resize(k);
        return results;
    }

private:
    struct Node {
        bool isWord = false;
        int frequency = 0;
        std::unordered_map<char, std::unique_ptr<Node>> children;
    };

    std::unique_ptr<Node> root_;

    static std::string normalize(const std::string& s) {
        std::string out;
        for (unsigned char c : s) {
            if (std::isalnum(c)) out.push_back(static_cast<char>(std::tolower(c)));
        }
        return out;
    }

    static void dfs(const Node* node, std::string& cur, std::vector<std::pair<std::string, int>>& out) {
        if (node->isWord) out.emplace_back(cur, node->frequency);
        for (const auto& [ch, child] : node->children) {
            cur.push_back(ch);
            dfs(child.get(), cur, out);
            cur.pop_back();
        }
    }
};

} // namespace algo
