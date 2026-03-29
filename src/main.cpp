#include <Windows.h>
#include <QApplication>
#include "logging/logger.hpp"
#include "app/application.hpp"


using namespace Logging;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Application::instance().start();

    return app.exec();
}

