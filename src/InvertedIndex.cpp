#include "InvertedIndex.h"
#include <sstream>
#include <algorithm>
#include <thread>
#include <mutex>

std::mutex index_mutex;

void InvertedIndex::UpdateDocumentBase(std::vector<std::string> input_docs) {
    docs = input_docs;
    freq_dictionary.clear();
    
    std::vector<std::thread> threads;
    std::vector<std::map<std::string, std::vector<Entry>>> local_indices(docs.size());
    
    for (size_t doc_id = 0; doc_id < docs.size(); ++doc_id) {
        threads.emplace_back([this, &local_indices, doc_id]() {
            std::map<std::string, size_t> word_count;
            std::istringstream iss(docs[doc_id]);
            std::string word;
            
            while (iss >> word) {
                std::transform(word.begin(), word.end(), word.begin(), ::tolower);
                word_count[word]++;
            }
            
            for (const auto& [w, count] : word_count) {
                local_indices[doc_id][w].push_back({doc_id, count});
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    for (const auto& local_index : local_indices) {
        for (const auto& [word, entries] : local_index) {
            for (const auto& entry : entries) {
                freq_dictionary[word].push_back(entry);
            }
        }
    }
}

std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) {
    std::string lower_word = word;
    std::transform(lower_word.begin(), lower_word.end(), lower_word.begin(), ::tolower);
    
    if (freq_dictionary.find(lower_word) != freq_dictionary.end()) {
        return freq_dictionary[lower_word];
    }
    
    return std::vector<Entry>();
}
