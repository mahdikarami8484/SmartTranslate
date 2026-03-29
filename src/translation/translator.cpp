#include "translator.hpp"

Translator::Translator(Ollama &client) : m_client(client) {}

std::string Translator::translate(
    const std::string& text,
    const std::string& targetLang
) {
    std::string sysPrompt = "You are a translation engine. Only output the translated text.";

    std::string prompt = "Translate the following text to " + targetLang +
        ". Return only the translated text.\n\n" + text;

    std::string response;

    if(!m_client.generate("translategemma:4b", prompt, response, sysPrompt))
        return "";

    return response;
}