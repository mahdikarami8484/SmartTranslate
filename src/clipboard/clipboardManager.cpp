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
    utf8_text = Helper::wstring_to_utf8(wide_text);
    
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

