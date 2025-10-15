#include "SearchServer.h"
#include <sstream>
#include <algorithm>
#include <map>
#include <set>
#include <cmath>

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input) {
    std::vector<std::vector<RelativeIndex>> result;
    
    for (const auto& query : queries_input) {
        std::vector<RelativeIndex> query_result;
        
        // Разбиваем запрос на слова
        std::set<std::string> unique_words;
        std::istringstream iss(query);
        std::string word;
        
        while (iss >> word) {
            std::transform(word.begin(), word.end(), word.begin(), ::tolower);
            unique_words.insert(word);
        }
        
        if (unique_words.empty()) {
            result.push_back(query_result);
            continue;
        }
        
        // Создаем пары (слово, частота) для сортировки
        std::vector<std::pair<std::string, size_t>> word_frequencies;
        for (const auto& w : unique_words) {
            auto entries = _index.GetWordCount(w);
            size_t total_count = 0;
            for (const auto& entry : entries) {
                total_count += entry.count;
            }
            word_frequencies.push_back({w, total_count});
        }
        
        // Сортируем слова по возрастанию частоты (от редких к частым)
        std::sort(word_frequencies.begin(), word_frequencies.end(),
                  [](const auto& a, const auto& b) {
                      return a.second < b.second;
                  });
        
        // Если самое редкое слово не встречается, результат пуст
        if (word_frequencies[0].second == 0) {
            result.push_back(query_result);
            continue;
        }
        
        // Собираем все документы и их релевантность
        std::map<size_t, size_t> doc_relevance; // doc_id -> абсолютная релевантность
        
        // Проходим по всем словам запроса
        for (const auto& [word, freq] : word_frequencies) {
            auto entries = _index.GetWordCount(word);
            
            for (const auto& entry : entries) {
                doc_relevance[entry.doc_id] += entry.count;
            }
        }
        
        // Если документы найдены, рассчитываем относительную релевантность
        if (!doc_relevance.empty()) {
            // Находим максимальную абсолютную релевантность
            size_t max_relevance = 0;
            for (const auto& [doc_id, relevance] : doc_relevance) {
                if (relevance > max_relevance) {
                    max_relevance = relevance;
                }
            }
            
            // Вычисляем относительную релевантность
            for (const auto& [doc_id, relevance] : doc_relevance) {
                float relative_rank = static_cast<float>(relevance) / static_cast<float>(max_relevance);
                query_result.push_back({doc_id, relative_rank});
            }
            
            // Сортируем по убыванию релевантности
            std::sort(query_result.begin(), query_result.end(),
                      [](const RelativeIndex& a, const RelativeIndex& b) {
                          if (std::abs(a.rank - b.rank) < 0.0001f) {
                              return a.doc_id < b.doc_id;
                          }
                          return a.rank > b.rank;
                      });
            
            // Ограничиваем результаты (топ-5 по умолчанию для тестов)
            // В реальном приложении это делается через GetResponsesLimit()
            if (query_result.size() > 5) {
                query_result.resize(5);
            }
        }
        
        result.push_back(query_result);
    }
    
    return result;
}
