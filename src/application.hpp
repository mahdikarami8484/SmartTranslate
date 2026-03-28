#pragma once

#include <memory>
#include <Windows.h>
#include "logging/logger.hpp"
#include "clipboardManager.hpp"

class Application {

    public:
    static Application& instance();
    void start();
    void loop();
    void shutdown();

    bool getRunning();

    private:
    bool m_running;

    private:
    Application();
    ~Application();

    public:
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

};