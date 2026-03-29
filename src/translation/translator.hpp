#pragma once

#include "ai/ollama.hpp"

class Translator {
    public:
    Translator(Ollama& client);

    std::string translate(const std::string& text, const std::string& targetLang);

    private:
    Ollama& m_client;
};