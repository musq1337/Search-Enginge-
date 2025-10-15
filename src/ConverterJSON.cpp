#include "ConverterJSON.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <filesystem>

using json = nlohmann::json;
namespace fs = std::filesystem;

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    std::vector<std::string> documents;
    
    if (!fs::exists("config.json")) {
        throw std::runtime_error("config file is missing");
    }
    
    std::ifstream config_file("config.json");
    if (!config_file.is_open()) {
        throw std::runtime_error("config file is missing");
    }
    
    json config;
    try {
        config_file >> config;
    } catch (const std::exception& e) {
        throw std::runtime_error("config file has incorrect format");
    }
    config_file.close();
    
    if (!config.contains("config")) {
        throw std::runtime_error("config file is empty");
    }
    
    /* 
    Проверка версий (можно раскомментировать при необходимости)
     if (config["config"].contains("version")) {
        std::string version = config["config"]["version"];
         if (version != "0.1") {
             throw std::runtime_error("config.json has incorrect file version");
         }
     } 
    */
    
    if (config["config"].contains("name")) {
        std::cout << "Starting " << config["config"]["name"] << std::endl;
    }
    
    if (!config.contains("files")) {
        return documents;
    }
    
    for (const auto& file_path : config["files"]) {
        std::string path = file_path;
        
        if (!fs::exists(path)) {
            std::cerr << "Warning: file " << path << " does not exist" << std::endl;
            continue;
        }
        
        std::ifstream doc_file(path);
        if (!doc_file.is_open()) {
            std::cerr << "Warning: cannot open file " << path << std::endl;
            continue;
        }
        
        std::string content;
        std::string line;
        while (std::getline(doc_file, line)) {
            if (!content.empty()) {
                content += " ";
            }
            content += line;
        }
        doc_file.close();
        
        documents.push_back(content);
    }
    
    return documents;
}

int ConverterJSON::GetResponsesLimit() {
    std::ifstream config_file("config.json");
    if (!config_file.is_open()) {
        return 5; 
    }
    
    json config;
    try {
        config_file >> config;
    } catch (const std::exception& e) {
        return 5; 
    }
    config_file.close();
    
    if (config.contains("config") && config["config"].contains("max_responses")) {
        return config["config"]["max_responses"];
    }
    
    return 5; 
}

std::vector<std::string> ConverterJSON::GetRequests() {
    std::vector<std::string> requests;
    
    if (!fs::exists("requests.json")) {
        std::cerr << "Warning: requests.json file is missing" << std::endl;
        return requests;
    }
    
    std::ifstream requests_file("requests.json");
    if (!requests_file.is_open()) {
        std::cerr << "Warning: cannot open requests.json" << std::endl;
        return requests;
    }
    
    json requests_json;
    try {
        requests_file >> requests_json;
    } catch (const std::exception& e) {
        std::cerr << "Warning: requests.json has incorrect format" << std::endl;
        return requests;
    }
    requests_file.close();
    
    if (requests_json.contains("requests")) {
        for (const auto& request : requests_json["requests"]) {
            requests.push_back(request);
        }
    }
    
    return requests;
}

void ConverterJSON::putAnswers(std::vector<std::vector<std::pair<int, float>>> answers) {
    json answers_json;
    
    for (size_t i = 0; i < answers.size(); ++i) {
        std::string request_id = "request" + std::string(3 - std::to_string(i + 1).length(), '0') + std::to_string(i + 1);
        
        if (answers[i].empty()) {
            answers_json["answers"][request_id]["result"] = "false";
        } else if (answers[i].size() == 1) {
            answers_json["answers"][request_id]["result"] = "true";
            answers_json["answers"][request_id]["docid"] = answers[i][0].first;
            answers_json["answers"][request_id]["rank"] = answers[i][0].second;
        } else {
            answers_json["answers"][request_id]["result"] = "true";
            
            for (const auto& [doc_id, rank] : answers[i]) {
                json relevance_item;
                relevance_item["docid"] = doc_id;
                relevance_item["rank"] = rank;
                answers_json["answers"][request_id]["relevance"].push_back(relevance_item);
            }
        }
    }
    
    std::ofstream answers_file("answers.json");
    if (answers_file.is_open()) {
        answers_file << answers_json.dump(4);
        answers_file.close();
        std::cout << "Answers saved to answers.json" << std::endl;
    } else {
        std::cerr << "Error: cannot create answers.json" << std::endl;
    }
}
