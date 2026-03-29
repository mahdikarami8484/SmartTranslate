#pragma once

#include <string>
#include <Windows.h>
#include "logging/logger.hpp"
#include <QFile>


class Helper {
    public:
    static std::wstring utf8_to_wstring(const std::string& str) {
        int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, NULL, 0);
        std::wstring wstr(size, 0);
        MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &wstr[0], size);
        return wstr;
    }

    static std::string wstring_to_utf8(const std::wstring& wstr)
    {
        if (wstr.empty())
            return {};

        int size_needed = WideCharToMultiByte(
            CP_UTF8,
            0,
            wstr.c_str(),
            -1,
            nullptr,
            0,
            nullptr,
            nullptr
        );

        if (size_needed <= 0) {
            { 
                using namespace Logging;
                LOG_ERROR("WideCharToMultiByte size calc failed");
            }
            return {};
        }

        std::string result(size_needed - 1, 0);
        int converted = WideCharToMultiByte(
            CP_UTF8,
            0,
            wstr.c_str(),
            -1,
            result.data(),
            size_needed,
            nullptr,
            nullptr
        );

        if (converted == 0) {
            {
                using namespace Logging;
                LOG_ERROR("WideCharToMultiByte conversion failed");
            }
            return {};
        }

        return result;
    }

    static QString loadStyleSheet(const QString& path)
    {
        QFile file(path);

        if (!file.open(QFile::ReadOnly))
            return "";

        return file.readAll();
    } 
};