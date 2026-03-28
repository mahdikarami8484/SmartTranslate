#pragma once

#include <string>
#include <Windows.h>
#include "logging/logger.hpp"

using namespace Logging;

class ClipboardManager {

    private:
    bool m_isClipboardOpen = false;
    
    public:
    ClipboardManager();
    ~ClipboardManager();

    bool getTextAsUtf8(std::string & utf8_text);


    private:
    bool openClipboard();
    bool closeClipboard();
    bool isFormatAvailable(UINT format) const;
    bool convertWStringToUTF8(const std::wstring& wstr, std::string& text);
    

    private: class ClipboardDataGuard {
    public:
        ClipboardDataGuard(HANDLE hData) : m_hData(hData), m_dataPtr(nullptr) {
            if (m_hData) {
                m_dataPtr = GlobalLock(m_hData);
            }
        }
        ~ClipboardDataGuard() {
            if (m_hData && m_dataPtr) {
                GlobalUnlock(m_hData);
            }
        }

        template <typename T>
        T* getData() const {
            return static_cast<T*>(m_dataPtr);
        }

        bool isValid() const {
            return m_dataPtr != nullptr;
        }

    private:
        HANDLE m_hData;
        LPVOID m_dataPtr;
    };
};