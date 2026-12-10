#include "initBD.h"
#include <QSqlQuery>
#include <QSqlError>

namespace LunchCraft {

    bool DbInitializer::initDatabase(const DbConfig& config) {
        if (!QSqlDatabase::isDriverAvailable("QPSQL")) {
            qCritical() << "[DB Error] QPSQL driver not found!";
            return false;
        }

        // Проверяем существование самой базы данных и создаем её, если нужно
        if (!ensureDatabaseExists(config)) {
            return false;
        }

        // Подключаемся уже к рабочей базе проекта
        QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL", DB_CONNECTION_NAME);
        db.setHostName(config.host);
        db.setPort(config.port);
        db.setDatabaseName(config.dbName);
        db.setUserName(config.user);
        db.setPassword(config.password);

        if (!db.open()) {
            qCritical() << "[DB Error] Failed to connect to DB" << config.dbName << ":" << db.lastError().text();
            return false;
        }

        qInfo() << "[DB] Connected to" << config.dbName;

        // Запускаем систему миграций
        return runMigrations(db);
    }

    bool DbInitializer::ensureDatabaseExists(const DbConfig& config) {
        const QString tempConnectionName = "LunchCraftSystemCheck";
        bool exists = false;
        bool success = false;

        {
            // Подключаемся к стандартной системной БД postgres
            QSqlDatabase sysDb = QSqlDatabase::addDatabase("QPSQL", tempConnectionName);
            sysDb.setHostName(config.host);
            sysDb.setPort(config.port);
            sysDb.setDatabaseName("postgres");
            sysDb.setUserName(config.user);
            sysDb.setPassword(config.password);

            if (!sysDb.open()) {
                qCritical() << "[DB Error] Failed to connect to system DB 'postgres':" << sysDb.lastError().text();
                return false;
            }

            // Ищем нашу базу в системном каталоге pg_database
            QSqlQuery query(sysDb);
            query.exec("SET lc_messages TO 'C';"); // Ошибки системной БД на английском
            query.prepare("SELECT 1 FROM pg_database WHERE datname = :dbname");
            query.bindValue(":dbname", config.dbName);

            if (!query.exec()) {
                qCritical() << "[DB Error] Failed to query pg_database:" << query.lastError().text();
            } else {
                exists = query.next();
                if (!exists) {
                    qInfo() << "[DB] Database" << config.dbName << "not found. Creating...";
                    QString createDbSql = QString("CREATE DATABASE \"%1\" ENCODING 'UTF8';").arg(config.dbName);
                    if (!query.exec(createDbSql)) {
                        qCritical() << "[DB Error] Failed to create database:" << query.lastError().text();
                    } else {
                        qInfo() << "[DB] Database" << config.dbName << "created successfully.";
                        success = true;
                    }
                } else {
                    qInfo() << "[DB] Database" << config.dbName << "already exists.";
                    success = true;
                }
            }

            query.clear();
            sysDb.close();
        }

        QSqlDatabase::removeDatabase(tempConnectionName);
        return success;
    }

    bool DbInitializer::runMigrations(QSqlDatabase& db) {
        QSqlQuery query(db);
        query.exec("SET lc_messages TO 'C';");
        query.exec("SET client_min_messages TO WARNING;");


        // Создаем таблицу для хранения истории примененных миграций
        const QString createMigrationTable = R"(
            CREATE TABLE IF NOT EXISTS schema_migrations (
                version INTEGER PRIMARY KEY,
                description TEXT NOT NULL,
                applied_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
            );
        )";

        if (!query.exec(createMigrationTable)) {
            qCritical() << "[DB Error] Failed to create schema_migrations table:" << query.lastError().text();
            return false;
        }

        int currentVersion = 0;
        if (query.exec("SELECT COALESCE(MAX(version), 0) FROM schema_migrations;") && query.next()) {
            currentVersion = query.value(0).toInt();
        } else {
            qCritical() << "[DB Error] Failed to get current schema version:" << query.lastError().text();
            return false;
        }

        qInfo() << "[DB] Current schema version:" << currentVersion;

        if (currentVersion < 1) {
            if (!migrationV1_InitialSchema(db)) {
                return false;
            }
        }

        qInfo() << "[DB] All migrations are up to date.";
        return true;
    }

    bool DbInitializer::migrationV1_InitialSchema(QSqlDatabase& db) {
        qInfo() << "[DB] Applying migration v1 (initial schema)...";

        if (!db.transaction()) {
            qCritical() << "[DB Error] Failed to start transaction for migration v1:" << db.lastError().text();
            return false;
        }

        QSqlQuery query(db);

        const QString sqlIngredients = R"(
            CREATE TABLE ingredients (
                id SERIAL PRIMARY KEY,
                name VARCHAR(150) NOT NULL UNIQUE,
                category VARCHAR(80) NOT NULL,
                calories INTEGER NOT NULL DEFAULT 0,
                price_per_100g NUMERIC(10, 2) NOT NULL DEFAULT 0.00,
                image_data BYTEA,
                image_format VARCHAR(10)
            );
        )";

        const QString sqlTemplates = R"(
            CREATE TABLE lunch_templates (
                id SERIAL PRIMARY KEY,
                title VARCHAR(200) NOT NULL,
                description TEXT,
                total_price NUMERIC(10, 2) NOT NULL DEFAULT 0.00,
                created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
            );
        )";

        const QString sqlTemplateIngredients = R"(
            CREATE TABLE template_ingredients (
                template_id INTEGER NOT NULL REFERENCES lunch_templates(id) ON DELETE CASCADE,
                ingredient_id INTEGER NOT NULL REFERENCES ingredients(id) ON DELETE RESTRICT,
                quantity_grams INTEGER NOT NULL DEFAULT 100,
                PRIMARY KEY (template_id, ingredient_id)
            );
        )";

        bool ok = query.exec(sqlIngredients)
               && query.exec(sqlTemplates)
               && query.exec(sqlTemplateIngredients)
               && query.exec("CREATE INDEX idx_ingredients_name ON ingredients(name);")
               && query.exec("CREATE INDEX idx_ingredients_category ON ingredients(category);")
               && query.exec("CREATE INDEX idx_templates_title ON lunch_templates(title);")
               && query.exec("INSERT INTO schema_migrations (version, description) VALUES (1, 'Initial schema with ingredients, templates and prices');");

        if (!ok) {
            qCritical() << "[DB Error] Failed to execute migration v1:" << query.lastError().text();
            db.rollback();
            return false;
        }

        if (!db.commit()) {
            qCritical() << "[DB Error] Failed to commit migration v1:" << db.lastError().text();
            db.rollback();
            return false;
        }

        qInfo() << "[DB] Migration v1 applied successfully.";
        return true;
    }

}
