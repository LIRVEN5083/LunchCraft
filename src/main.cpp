#include <QCoreApplication>
#include <QSqlQuery>
#include <QSqlError>
#include <iostream>
#include "core.h"
#include "initBD.h"

// Направляем все логи Qt в обычный белый поток вывода (stdout)
void cleanMessageHandler(QtMsgType type, const QMessageLogContext&, const QString& msg) {
    QString prefix;
    switch (type) {
        case QtDebugMsg:    prefix = "[DEBUG] "; break;
        case QtInfoMsg:     prefix = "[INFO]  "; break;
        case QtWarningMsg:  prefix = "[WARN]  "; break;
        case QtCriticalMsg: prefix = "[ERROR] "; break;
        case QtFatalMsg:    prefix = "[FATAL] "; break;
    }
    std::cout << (prefix + msg).toStdString() << std::endl;
}

int main(int argc, char *argv[]) {
    qInstallMessageHandler(cleanMessageHandler);

    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName(LunchCraft::APP_NAME);
    QCoreApplication::setApplicationVersion(LunchCraft::APP_VERSION);

    qInfo() << "=== DB Initialization Test:" << LunchCraft::APP_NAME << "===";

    LunchCraft::DbConfig config;
    config.host = "localhost";
    config.port = 5432;
    config.dbName = "lunchcraft_db";
    config.user = "postgres";
    config.password = "1234"; // <-- Замени на свой пароль

    // Запускаем проверку/создание БД и миграции
    if (!LunchCraft::DbInitializer::initDatabase(config)) {
        qCritical() << "[FAIL] Database initialization failed!";
        return -1;
    }

    // Контрольная проверка: читаем список таблиц из созданной базы
    QSqlDatabase db = QSqlDatabase::database(LunchCraft::DB_CONNECTION_NAME);
    QSqlQuery query(db);

    const QString checkTablesSql = R"(
        SELECT table_name
        FROM information_schema.tables
        WHERE table_schema = 'public'
        ORDER BY table_name;
    )";

    if (query.exec(checkTablesSql)) {
        qInfo() << "Tables in database" << config.dbName << ":";
        while (query.next()) {
            qInfo() << "  -" << query.value(0).toString();
        }
    } else {
        qWarning() << "[WARN] Failed to fetch table list:" << query.lastError().text();
    }

    qInfo() << "=== Test finished successfully ===";
    return 0;
}
