#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace algo {

class KMPContextAutocomplete {
public:
    void addHistory(const std::string& text) {
        if (!history_.empty()) history_.push_back(' ');
        for (unsigned char c : text) {
            history_.push_back(static_cast<char>(std::tolower(c)));
        }
    }

    static std::vector<int> computeLPS(const std::string& pat) {
        std::vector<int> lps(pat.size(), 0);
        int len = 0;
        for (size_t i = 1; i < pat.size(); ) {
            if (pat[i] == pat[len]) {
                lps[i++] = ++len;
            } else if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i++] = 0;
            }
        }
        return lps;
    }

    static std::vector<size_t> kmpSearch(const std::string& text, const std::string& pat) {
        std::vector<size_t> matches;
        if (pat.empty() || text.size() < pat.size()) return matches;
        auto lps = computeLPS(pat);
        size_t i = 0, j = 0;
        while (i < text.size()) {
            if (text[i] == pat[j]) {
                ++i; ++j;
                if (j == pat.size()) {
                    matches.push_back(i - j);
                    j = lps[j - 1];
                }
            } else if (j != 0) {
                j = lps[j - 1];
            } else {
                ++i;
            }
        }
        return matches;
    }

    // Suggests next tokens/completions following occurrences of `context` in user history
    std::vector<std::pair<std::string, int>> suggestFromContext(const std::string& rawContext, size_t k = 5) const {
        std::string ctx;
        for (unsigned char c : rawContext) ctx.push_back(static_cast<char>(std::tolower(c)));
        if (ctx.empty()) return {};

        auto positions = kmpSearch(history_, ctx);
        std::unordered_map<std::string, int> counts;

        for (size_t pos : positions) {
            size_t end = pos + ctx.size();
            while (end < history_.size() && history_[end] == ' ') ++end;
            size_t start = end;
            while (end < history_.size() && !std::isspace(static_cast<unsigned char>(history_[end]))) ++end;
            if (end > start) {
                counts[history_.substr(start, end - start)]++;
            }
        }

        std::vector<std::pair<std::string, int>> res(counts.begin(), counts.end());
        std::sort(res.begin(), res.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
        if (res.size() > k) res.resize(k);
        return res;
    }

private:
    std::string history_;
};

} // namespace algo
