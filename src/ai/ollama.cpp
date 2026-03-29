#include "ollama.hpp"
#include <iostream>

using namespace Logging;

Ollama::Ollama(std::string baseUrl) : m_baseUrl(baseUrl)
{
    m_httpClient = std::make_unique<HTTPClient>();
    getModels(true);
}

bool Ollama::generate(const std::string &model, const std::string &prompt, std::string &response, 
    const std::string &systemPrompt, bool stream)
{ 
    QJsonObject obj;
    obj["model"] = model.c_str();
    obj["prompt"] = prompt.c_str();
    obj["stream"] = stream;

    if (!systemPrompt.empty())
        obj["system"] = systemPrompt.c_str();

    QJsonDocument doc(obj);

    std::string body = doc.toJson(QJsonDocument::Compact).toStdString();

    try {
        std::map<std::string,std::string> headers;
        headers["Content-Type"] = "application/json";

        response = m_httpClient->sendPostRequest(
            m_baseUrl + "/api/generate/",
            body, 
            headers
        );
        
        response = parseResponse(response);
        return true;

    } catch (const HTTPException& e) {
        LOG_ERROR("HTTP Error: %s", e.what());
        return false;
    }
}

std::vector<std::string> Ollama::getModels(bool refresh)
{
    if(!m_models.empty() && !refresh)
        return m_models;

    m_models.clear();    

    try {
        std::map<std::string,std::string> headers;
        headers["Content-Type"] = "application/json";

        std::string res = m_httpClient->sendGetRequest(
            m_baseUrl + "/api/tags",
            headers
        );
        
        QJsonParseError err;
        QJsonDocument jdoc = QJsonDocument::fromJson(
            QByteArray::fromStdString(res), &err
        );

        if (err.error != QJsonParseError::NoError)
            return m_models;

        QJsonObject root = jdoc.object();
        QJsonArray models = root["models"].toArray();

        for (const QJsonValue &val : models)
        {
            QJsonObject obj = val.toObject();
            QString name = obj["name"].toString();

            if (!name.isEmpty())
                m_models.push_back(name.toStdString());
        }

        return m_models;

    } catch (const HTTPException& e) {
        LOG_ERROR("HTTP Error: %s", e.what());
        return m_models;
    }
}

std::string Ollama::parseResponse(std::string res)
{
    std::string recv = "";

    QString qstr = QString::fromStdString(res);

    QStringList lines = qstr.split("\n", Qt::SkipEmptyParts);

    for (const QString& line : lines)
    {
        QJsonParseError err;

        QJsonDocument doc = QJsonDocument::fromJson(line.toUtf8(), &err);

        if (err.error != QJsonParseError::NoError)
            continue;

        QJsonObject obj = doc.object();

        QString text = obj["response"].toString();
        bool done = obj["done"].toBool();
        
        recv += text.toStdString();

        if (done)
            break;
    }

    return recv;
}
