// src/skills/skill_index.cpp — YOU IMPLEMENT. Spec §6.3.

#include "skills/skill_index.h"
#include "util/min_heap.h"
#include "util/text.h"

void SkillIndex::add(std::size_t doc_id, std::string_view text) {
    for (const std::string& word : unique_tokens(text)) {
        postings_[word].push_back(doc_id);
    }
}

const std::vector<std::size_t>* SkillIndex::postings(std::string_view word) const {
    auto it = postings_.find(std::string(word));
    if (it != postings_.end()) {
        return &it->second;
    }
    return nullptr;
}

std::size_t SkillIndex::word_count() const noexcept {
    return postings_.size();
}

std::vector<std::size_t> SkillIndex::search(std::string_view query, std::size_t k) const {
    std::unordered_map<std::size_t, std::size_t> score;
    for (const std::string& word : unique_tokens(query)) {
        if (postings(word) != nullptr) {
            for (const auto& doc_id : *postings(word)) {
                score[doc_id]++;
            }
        }
    }
    std::vector<std::pair<std::size_t, std::size_t>> scoreList;
    for (const auto& item : score) {
        scoreList.push_back({item.second, item.first});
    }
    std::vector<std::pair<std::size_t, std::size_t>> topScores = top_k(scoreList, k, [](const auto& a, const auto& b) {
        if (a.first == b.first) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    std::vector<std::size_t> scoresFinal;
    for (const auto& num : topScores) {
        scoresFinal.push_back(num.second);
    }
    return scoresFinal;
}
