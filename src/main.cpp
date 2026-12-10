#include <QMessageBox>
#include <QDateTime>
#include <iostream>
#include "core.h"
#include "QtInit.h"
#include "initBD.h"
#include "DatabaseManager.h"
#include "interface.h"

// Направляем все логи Qt в стандартный белый поток вывода с меткой времени
void cleanMessageHandler(QtMsgType type, const QMessageLogContext&, const QString& msg) {
    QString timestamp = QDateTime::currentDateTime().toString("HH:mm:ss");
    QString prefix;
    switch (type) {
        case QtDebugMsg:    prefix = "[DEBUG] "; break;
        case QtInfoMsg:     prefix = "[INFO]  "; break;
        case QtWarningMsg:  prefix = "[WARN]  "; break;
        case QtCriticalMsg: prefix = "[ERROR] "; break;
        case QtFatalMsg:    prefix = "[FATAL] "; break;
    }
    std::cout << "[" << timestamp.toStdString() << "] "
              << (prefix + msg).toStdString() << std::endl;
}

int main(int argc, char* argv[]) {
    qInstallMessageHandler(cleanMessageHandler);
    qInfo() << "Starting" << LunchCraft::APP_NAME << "v" + LunchCraft::APP_VERSION;

    auto app = LunchCraft::QtInit::initApp(argc, argv);
    qInfo() << "[UI] QApplication initialized.";

    // Конфигурация подключения к PostgreSQL
    LunchCraft::DbConfig config;
    config.host = "localhost";
    config.port = 5432;
    config.dbName = "lunchcraft_db";
    config.user = "postgres";
    config.password = "1234";


    if (!LunchCraft::DbInitializer::initDatabase(config)) {
        qCritical() << "[FATAL] Database initialization failed. Aborting startup.";
        QMessageBox::critical(
            nullptr,
            "Ошибка подключения к БД",
            "Не удалось подключиться к PostgreSQL или инициализировать таблицы.\nПроверьте параметры подключения и службу PostgreSQL."
        );
        return -1;
    }

    LunchCraft::DatabaseManager dbManager;
    LunchCraft::MainWindow window(dbManager);
    window.show();
    qInfo() << "[UI] MainWindow opened and ready.";

    int exitCode = app->exec();
    qInfo() << "[APP] Exiting with code:" << exitCode;
    return exitCode;
}
