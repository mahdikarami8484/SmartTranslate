#include <Windows.h>
#include <QApplication>
#include <QFontDatabase>
#include "logging/logger.hpp"
#include "app/application.hpp"
#include "utils/helper.hpp"

using namespace Logging;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    app.setQuitOnLastWindowClosed(false);
    app.setStyleSheet(Helper::loadStyleSheet(":/styles/styles.qss"));
    QFontDatabase::addApplicationFont(":/fonts/Vazir.ttf");

    Application::instance().start();

    int result = app.exec();

    Application::instance().shutdown();

    return result;
}

