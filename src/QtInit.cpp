#include "QtInit.h"
#include "core.h"
#include <QFont>

namespace LunchCraft {

    std::unique_ptr<QApplication> QtInit::initApp(int& argc, char** argv) {
        auto app = std::make_unique<QApplication>(argc, argv);

        // Установка метаданных приложения
        QApplication::setApplicationName(APP_NAME);
        QApplication::setApplicationVersion(APP_VERSION);

        // Базовый шрифт для единообразного вида на Windows и Rocky Linux
        QFont defaultFont("Segoe UI", 10);
        defaultFont.setStyleHint(QFont::SansSerif);
        app->setFont(defaultFont);

        return app;
    }

}
