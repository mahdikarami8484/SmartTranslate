#pragma once

#include <memory>
#include <Windows.h>
#include "logging/logger.hpp"
#include "clipboard/clipboardManager.hpp"
class ClipboardWatcher;
#include "ai/ollama.hpp"
#include "translation/translator.hpp"
#include "gui/floatingButton.hpp"
#include "gui/settingsWindow.hpp"
#include "gui/floatingTooltip.hpp"

class Application {

    public:
    static Application& instance();
    void start();
    void loop();
    void shutdown();

    bool getRunning();

    private:
    bool m_running;
    HWND hwnd;

    private:
    FloatingButton* floatingButton;
    SettingsWindow* settingsWindow;
    
    public:
    FloatingTooltip* tooltip;

    public:
    std::unique_ptr<ClipboardManager> clipboard;
    std::unique_ptr<Ollama> ollama;
    std::unique_ptr<Translator> translator;
    std::unique_ptr<ClipboardWatcher> clipboardWatcher;

    private:
    Application();
    ~Application();

    public:
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

};