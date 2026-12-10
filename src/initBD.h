#pragma once

#include "core.h"
#include <QSqlDatabase>

namespace LunchCraft {

    // Параметры подключения к PostgreSQL
    struct DbConfig {
        QString host = "localhost";
        int port = 5432;
        QString dbName = "lunchcraft_db";
        QString user = "postgres";
        QString password = "";
    };

    class DbInitializer {
    public:
        // Полный цикл: поиск/создание БД -> подключение -> запуск миграций
        static bool initDatabase(const DbConfig& config);

    private:
        // Проверяет наличие БД на сервере и создает её при необходимости
        static bool ensureDatabaseExists(const DbConfig& config);

        // Создает таблицу учета версий и накатывает недостающие миграции
        static bool runMigrations(QSqlDatabase& db);

        // Конкретные шаги миграций
        static bool migrationV1_InitialSchema(QSqlDatabase& db);
    };

}
