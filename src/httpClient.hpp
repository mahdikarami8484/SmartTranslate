#pragma once

#include <Windows.h>
#include <winhttp.h>
#include <stdexcept>
#include <map>
#include <string>
#include <vector>
#include "logging/logger.hpp"

#pragma comment(lib, "winhttp.lib")

class HTTPException : public std::runtime_error {
    public:
    HTTPException(const std::string& message, DWORD errorCode);

    DWORD getErrorCode() const;

    private:
    DWORD m_errorCode;

};

class HTTPClient {
    public:
    HTTPClient(const std::wstring& userAgent = L"HTTPClient/1.0",
                DWORD proxyType = WINHTTP_ACCESS_TYPE_DEFAULT_PROXY);
    ~HTTPClient();

    public:
    std::string sendPostRequest(const std::string& url,
                                const std::string& jsonData,
                                const std::map<std::string, std::string>& headers = {}
                            );
    std::string sendGetRequest(const std::string& url,
                                const std::map<std::string, std::string>& headers = {}
                            );

    private:
    std::string sendRequestInternal(const std::string& url,
                                    const std::string& method,
                                    const std::string& requestBody,
                                    const std::map<std::string, std::string>& headers = {}
                                );
    
    void cleanupHandles(HINTERNET hReq, HINTERNET hConn);

    std::wstring utf8_to_wide(const std::string& str);

    private:
    HINTERNET m_session;
    DWORD m_proxyType;
};