#include "application.hpp"
#include "clipboard/clipboardWatcher.hpp"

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

    ollama = std::make_unique<Ollama>();
    translator = std::make_unique<Translator>(*ollama);
    clipboardWatcher = std::make_unique<ClipboardWatcher>(*translator);

    floatingButton = new FloatingButton();
    settingsWindow = new SettingsWindow();
    tooltip = new FloatingTooltip();

    QObject::connect(
        floatingButton,
        &FloatingButton::clicked,
        [this]()
        {
            settingsWindow->show();
            settingsWindow->raise();
            settingsWindow->activateWindow();
            settingsWindow->setFocus();
            settingsWindow->showNormal();
        }
    );

    floatingButton->show();

    m_running = true;
}

void Application::loop() {}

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