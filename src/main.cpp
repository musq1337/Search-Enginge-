#include <iostream>
#include "ConverterJSON.h"
#include "InvertedIndex.h"
#include "SearchServer.h"

int main() {
    try {
        // конвертер JSON
        ConverterJSON converter;
        
        // документы из config.json
        std::cout << "Loading documents from config.json..." << std::endl;
        auto documents = converter.GetTextDocuments();
        std::cout << "Loaded " << documents.size() << " documents" << std::endl;
        
        std::cout << "Building inverted index..." << std::endl;
        InvertedIndex index;
        index.UpdateDocumentBase(documents);
        std::cout << "Index built successfully" << std::endl;
        
        // поисковый сервер
        SearchServer server(index);
        
        // запросы из requests.json
        std::cout << "Loading requests from requests.json..." << std::endl;
        auto requests = converter.GetRequests();
        std::cout << "Loaded " << requests.size() << " requests" << std::endl;
        
        if (requests.empty()) {
            std::cout << "No requests to process" << std::endl;
            return 0;
        }
        
        // поиск
        std::cout << "Processing search requests..." << std::endl;
        auto search_results = server.search(requests);
        
        // лимит ответов
        int max_responses = converter.GetResponsesLimit();
        
        std::vector<std::vector<std::pair<int, float>>> answers;
        for (auto& result : search_results) {
            std::vector<std::pair<int, float>> limited_result;
            
            int count = 0;
            for (const auto& item : result) {
                if (count >= max_responses) break;
                limited_result.push_back({item.doc_id, item.rank});
                count++;
            }
            
            answers.push_back(limited_result);
        }
        
        // Сохраняем результаты в answers.json
        std::cout << "Saving results to answers.json..." << std::endl;
        converter.putAnswers(answers);
        
        std::cout << "Search completed successfully!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
