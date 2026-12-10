#include <QCoreApplication>
#include <iostream>
#include "core.h"
#include "initBD.h"
#include "DatabaseManager.h"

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

    LunchCraft::DbConfig config;
    config.host = "localhost";
    config.port = 5432;
    config.dbName = "lunchcraft_db";
    config.user = "postgres";
    config.password = "1234";

    if (!LunchCraft::DbInitializer::initDatabase(config)) {
        qCritical() << "[FAIL] Database init failed!";
        return -1;
    }

    LunchCraft::DatabaseManager dbManager;
    if (!dbManager.isConnected()) {
        qCritical() << "[FAIL] DatabaseManager is not connected!";
        return -1;
    }

    qInfo() << "\n=== 1. Testing Ingredient Creation ===";
    LunchCraft::Ingredient chicken;
    chicken.name = "Test_Chicken_Breast";
    chicken.category = "Meat";
    chicken.calories = 165;
    chicken.pricePer100g = 85.50;
    chicken.imageData = QByteArray("FAKE_PNG_BYTES_12345");
    chicken.imageFormat = "PNG";

    LunchCraft::Ingredient rice;
    rice.name = "Test_Basmati_Rice";
    rice.category = "Garnish";
    rice.calories = 130;
    rice.pricePer100g = 35.00;

    int chickenId = dbManager.addIngredient(chicken);
    int riceId = dbManager.addIngredient(rice);

    if (chickenId < 0 || riceId < 0) {
        qCritical() << "[FAIL] Could not insert test ingredients!";
        return -1;
    }
    chicken.id = chickenId;
    rice.id = riceId;

    qInfo() << "\n=== 2. Testing Transaction Rollback (Broken Lunch) ===";
    LunchCraft::LunchTemplate brokenLunch;
    brokenLunch.title = "Broken_Rollback_Lunch";
    brokenLunch.description = "Must NOT exist in DB after rollback";
    brokenLunch.totalPrice = 500.0;

    LunchCraft::Ingredient invalidIng;
    invalidIng.id = 999999; // Несуществующий ID для вызова ошибки внешнего ключа

    brokenLunch.items.append({ chicken, 150 });
    brokenLunch.items.append({ invalidIng, 100 }); // На этом шаге транзакция должна упасть и откатиться

    int brokenId = dbManager.addLunchTemplate(brokenLunch);
    if (brokenId == -1) {
        qInfo() << "[OK] Transaction rolled back as expected (returned -1).";
    } else {
        qCritical() << "[FAIL] Broken lunch was saved! Rollback failed!";
        return -1;
    }

    // Проверяем, что в таблице lunch_templates не осталось мусора от откатившейся транзакции
    for (const auto& tpl : dbManager.getAllLunchTemplates()) {
        if (tpl.title == "Broken_Rollback_Lunch") {
            qCritical() << "[FAIL] Orphaned lunch record found after rollback!";
            return -1;
        }
    }
    qInfo() << "[OK] Verified: no orphaned records in lunch_templates.";

    qInfo() << "\n=== 3. Testing Valid Transaction Commit (Full Lunch) ===";
    LunchCraft::LunchTemplate validLunch;
    validLunch.title = "Test_Fitness_Lunch";
    validLunch.description = "Chicken + Rice combo";
    validLunch.totalPrice = 240.00;
    validLunch.items.append({ chicken, 200 });
    validLunch.items.append({ rice, 150 });

    int lunchId = dbManager.addLunchTemplate(validLunch);
    if (lunchId < 0) {
        qCritical() << "[FAIL] Failed to commit valid lunch!";
        return -1;
    }

    auto fetchedLunch = dbManager.getLunchTemplateById(lunchId);
    if (fetchedLunch.has_value() && fetchedLunch->items.size() == 2) {
        qInfo() << "[OK] Fetched lunch:" << fetchedLunch->title
                << "| Price:" << fetchedLunch->totalPrice
                << "| Items count:" << fetchedLunch->items.size();
        for (const auto& item : fetchedLunch->items) {
            qInfo() << "   ->" << item.ingredient.name << ":" << item.quantityGrams << "g";
        }
    } else {
        qCritical() << "[FAIL] Fetched lunch data mismatch!";
        return -1;
    }

    qInfo() << "\n=== 4. Testing Foreign Key Protection (ON DELETE RESTRICT) ===";
    if (!dbManager.deleteIngredient(chickenId)) {
        qInfo() << "[OK] Protected: cannot delete ingredient while used in a lunch.";
    } else {
        qCritical() << "[FAIL] Ingredient was deleted despite being used in a lunch!";
        return -1;
    }

    qInfo() << "\n=== 5. Testing Lunch Update & Cleanup ===";
    fetchedLunch->title = "Test_Fitness_Lunch_Updated";
    fetchedLunch->totalPrice = 190.00;
    fetchedLunch->items.removeLast(); // Оставляем только курицу

    if (dbManager.updateLunchTemplate(*fetchedLunch)) {
        auto updatedCheck = dbManager.getLunchTemplateById(lunchId);
        qInfo() << "[OK] Updated lunch items count:" << updatedCheck->items.size()
                << "| New price:" << updatedCheck->totalPrice;
    } else {
        qCritical() << "[FAIL] Failed to update lunch!";
        return -1;
    }

    // Удаляем тестовый обед (каскадно удалит связи) и затем тестовые ингредиенты
    if (dbManager.deleteLunchTemplate(lunchId)
        && dbManager.deleteIngredient(chickenId)
        && dbManager.deleteIngredient(riceId)) {
        qInfo() << "[OK] Cleanup completed successfully.";
    } else {
        qCritical() << "[FAIL] Cleanup failed!";
        return -1;
    }

    qInfo() << "\n=== ALL TRANSACTION & CRUD TESTS PASSED ===";
    return 0;
}
