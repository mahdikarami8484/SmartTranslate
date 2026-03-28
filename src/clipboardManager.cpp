#include "clipboardManager.hpp"

ClipboardManager::ClipboardManager() {}

ClipboardManager::~ClipboardManager() {
    if(m_isClipboardOpen)
        closeClipboard();
}

bool ClipboardManager::getTextAsUtf8(std::string & utf8_text) {
    if (!openClipboard()) {
        LOG_ERROR("Failed to open clipboard.");
        return false;
    }

    if (!isFormatAvailable(CF_UNICODETEXT)) {
        LOG_WARNING("Clipboard does not contain Unicode text.");
        closeClipboard();
        return false;
    }

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData == NULL) {
        LOG_ERROR("Failed to get clipboard data.");
        closeClipboard();
        return false;
    }

    ClipboardDataGuard guard(hData);
    WCHAR* pszText = guard.getData<WCHAR>();

    if (pszText == nullptr) {
        LOG_ERROR("Failed to lock clipboard data.");
        closeClipboard();
        return false;
    }

    std::wstring wide_text(pszText);
    convertWStringToUTF8(wide_text, utf8_text);

    LOG_INFO("Successfully retrieved and converted clipboard text.");
    
    closeClipboard();

    return true;

}

bool ClipboardManager::openClipboard() {
    if(!m_isClipboardOpen){ 
        m_isClipboardOpen = OpenClipboard(NULL);
    }

    return m_isClipboardOpen;
}

bool ClipboardManager::closeClipboard() {
    if(m_isClipboardOpen)
        m_isClipboardOpen = !CloseClipboard();

    return !m_isClipboardOpen;
}

bool ClipboardManager::isFormatAvailable(UINT format) const
{
    return IsClipboardFormatAvailable(format);
}

bool ClipboardManager::convertWStringToUTF8(const std::wstring& wstr, std::string& text) {
    if (wstr.empty()) {
        return false;
    }

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), NULL, 0, NULL, NULL);
    if (size_needed == 0) {
        LOG_ERROR("WideCharToMultiByte failed to calculate size.");
        return false;
    }

    std::string utf8_string(size_needed, 0);
    int result = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &utf8_string[0], size_needed, NULL, NULL);

    if (result == 0) {
        LOG_ERROR("WideCharToMultiByte failed to convert string.");
        return false;
    }

    text = utf8_string;
    
    return true;
}
