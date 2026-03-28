#include "application.hpp"

using namespace Logging;

Application::Application() : m_running(false) {
    return;
}

Application::~Application()
{
    if(m_running)
        shutdown();
}

Application &Application::instance() {
    static Application instance;
    return instance;
}

void Application::start() {
    if(m_running) return;

    LOG_INFO("[Application] Application Start.");

    Logger::Instance().Start();

    LOG_INFO("[Application] Application is running...!");

    m_running = true;
}

void Application::loop() {

    std::unique_ptr<ClipboardManager> clipManager = std::make_unique<ClipboardManager>();

    if((GetKeyState(VK_CONTROL) & 0x8000) && (GetKeyState('C') & 0x8000)) {
        std::string text;
        if(!clipManager->getTextAsUtf8(text)) return;
        LOG_INFO("message: %s", text.c_str());
    }

}

void Application::shutdown() {
    if(!m_running) return;

    m_running = false;

    Logger::Instance().Stop();

    LOG_INFO("[Application] Application Shutdown.");
}

bool Application::getRunning()
{
    return m_running;
}
