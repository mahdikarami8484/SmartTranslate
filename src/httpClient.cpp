#include "httpClient.hpp"
#include <iostream>

using namespace Logging;

HTTPException::HTTPException(const std::string &message, DWORD errorCode) 
        : std::runtime_error(message + " (WinHTTP Error Code: " + std::to_string(errorCode) + ")"),
        m_errorCode(errorCode) {}

DWORD HTTPException::getErrorCode() const {
    return m_errorCode;
}

HTTPClient::HTTPClient(const std::wstring &userAgent, DWORD proxyType) 
        : m_session(nullptr), m_proxyType(proxyType) {
    
    m_session = WinHttpOpen(userAgent.c_str(), m_proxyType,
                            WINHTTP_NO_PROXY_NAME,
                            WINHTTP_NO_PROXY_BYPASS,
                            0
        );
    
    if(!m_session)
        throw HTTPException("Failed to initialize WinHTTP session.", GetLastError());
}

HTTPClient::~HTTPClient() {
    if (m_session) {
        WinHttpCloseHandle(m_session);
        m_session = nullptr;
    }
}

std::string HTTPClient::sendPostRequest(const std::string &url, 
    const std::string &jsonData, const std::map<std::string, std::string> &headers)
{
    return sendRequestInternal(url, "POST", jsonData, headers);
}

std::string HTTPClient::sendGetRequest(const std::string &url, 
    const std::map<std::string, std::string> &headers)
{
    return sendRequestInternal(url, "GET", "", headers);
}

std::string HTTPClient::sendRequestInternal(const std::string &url, 
    const std::string &method, const std::string &requestBody, 
    const std::map<std::string, std::string> &headers)
{
    HINTERNET hConnect = nullptr;
    HINTERNET hRequest = nullptr;
    std::string responseString;
    std::vector<char> buffer(4096);

    URL_COMPONENTS urlComp;
    memset(&urlComp, 0, sizeof(urlComp));
    urlComp.dwStructSize = sizeof(urlComp);
    urlComp.dwSchemeLength    = -1;
    urlComp.dwHostNameLength  = -1;
    urlComp.dwUrlPathLength   = -1;
    urlComp.dwExtraInfoLength = -1;

    std::wstring wurl = utf8_to_wide(url);

    if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &urlComp)) {
        throw HTTPException("Failed to crack URL.", GetLastError());
    }

    INTERNET_PORT port = urlComp.nPort;

    std::wstring host(urlComp.lpszHostName, urlComp.dwHostNameLength);
    
    std::wcout << host << std::endl;
    

    hConnect = WinHttpConnect(m_session,
                                host.c_str(),
                                port,
                                0);
    if (!hConnect) {
        throw HTTPException("Failed to establish WinHTTP connection.", GetLastError());
    }

    DWORD openRequestFlags = 0;
    if (urlComp.nScheme == INTERNET_SCHEME_HTTPS) {
        openRequestFlags = WINHTTP_FLAG_SECURE;
    }

    std::wstring wMethod, wPath;
    wMethod.assign(method.begin(), method.end());
    wPath.assign(urlComp.lpszUrlPath, urlComp.lpszUrlPath + urlComp.dwUrlPathLength);
    
    hRequest = WinHttpOpenRequest(hConnect,
                                    wMethod.c_str(),
                                    wPath.c_str(),
                                    NULL, // HTTP version
                                    WINHTTP_NO_REFERER,
                                    WINHTTP_DEFAULT_ACCEPT_TYPES,
                                    openRequestFlags);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        throw HTTPException("Failed to open WinHTTP request.", GetLastError());
    }

    for (const auto& pair : headers) {
            std::wstring headerKeyW(pair.first.begin(), pair.first.end());
            std::wstring headerValueW(pair.second.begin(), pair.second.end());
            std::wstring fullHeader = headerKeyW + L": " + headerValueW;

            if (!WinHttpAddRequestHeaders(hRequest, fullHeader.c_str(), (DWORD)-1, WINHTTP_ADDREQ_FLAG_ADD)) {
                cleanupHandles(hRequest, hConnect);
                throw HTTPException("Failed to add custom header: " + pair.first, GetLastError());
            }
    }

    DWORD dataLength = (method == "POST" || method == "PUT") ? static_cast<DWORD>(requestBody.length()) : 0;
    if (!WinHttpSendRequest(hRequest,
                            WINHTTP_NO_ADDITIONAL_HEADERS, 
                            0,
                            (dataLength > 0) ? (LPVOID)requestBody.c_str() : NULL,
                            dataLength,
                            dataLength,
                            NULL)) { 
        cleanupHandles(hRequest, hConnect);
        throw HTTPException("Failed to send WinHTTP request.", GetLastError());
    }

    if (!WinHttpReceiveResponse(hRequest, NULL)) {
        cleanupHandles(hRequest, hConnect);
        throw HTTPException("Failed to receive WinHTTP response.", GetLastError());
    }

    DWORD bytesRead = 0;
    do {
        DWORD dwSize = sizeof(buffer);
        DWORD dwDownloaded = 0;
        if (!WinHttpQueryDataAvailable(hRequest, &dwDownloaded)) {
                cleanupHandles(hRequest, hConnect);
                throw HTTPException("Failed to query data available.", GetLastError());
        }

        if (dwDownloaded == 0) break;

       
        if (!WinHttpReadData(hRequest, (LPVOID)buffer.data(), static_cast<DWORD>(buffer.size()), &bytesRead)) {
                cleanupHandles(hRequest, hConnect);
                throw HTTPException("Failed to read WinHTTP data.", GetLastError());
        }
        responseString.append(buffer.data(), bytesRead);

    } while (bytesRead > 0);

    cleanupHandles(hRequest, hConnect);

    return responseString;
}

void HTTPClient::cleanupHandles(HINTERNET hReq, HINTERNET hConn) {
    if (hReq) WinHttpCloseHandle(hReq);
    if (hConn) WinHttpCloseHandle(hConn);
}

std::wstring HTTPClient::utf8_to_wide(const std::string& str) {
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(),
                                          (int)str.size(), NULL, 0);

    std::wstring wstr(size_needed, 0);

    MultiByteToWideChar(CP_UTF8, 0, str.c_str(),
                        (int)str.size(), &wstr[0], size_needed);

    return wstr;
}