#pragma once 

#include <string>
#include "network/httpClient.hpp"
#include <memory>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include "logging/logger.hpp"
#include <vector>

class Ollama {

    public:
    Ollama(std::string baseUrl = "http://127.0.0.1:11434");
    ~Ollama() {}

    public:
    bool generate(const std::string& model,
                    const std::string& prompt,
                    std::string& response,
                    const std::string& systemPrompt = "",
                    bool stream = false
                );
    std::vector<std::string> getModels(bool refresh = false);

    std::string parseResponse(std::string res);

    private:
    std::string m_baseUrl;
    std::unique_ptr<HTTPClient> m_httpClient;
    std::vector<std::string> m_models;

};
