#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>

namespace LunchCraft
{
    DatabaseManager::DatabaseManager(const QString& connectionName)
        : m_connectionName(connectionName) {}

    QSqlDatabase DatabaseManager::getDatabase() const {
        return QSqlDatabase::database(m_connectionName);
    }

    bool DatabaseManager::isConnected() const {
        QSqlDatabase db = getDatabase();
        return db.isValid() && db.isOpen();
    }

    QVector<Ingredient> DatabaseManager::getAllIngredients() const {
        QVector<Ingredient> list;
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return list;

        QSqlQuery query(db);
        const QString sql = R"(
            SELECT id, name, category, calories, price_per_100g, image_data, image_format
            FROM ingredients
            ORDER BY category ASC, name ASC;
        )";

        if (!query.exec(sql)) {
            qCritical() << "[DB Error] Failed to fetch ingredients:" << query.lastError().text();
            return list;
        }

        while (query.next()) {
            Ingredient item;
            item.id = query.value(0).toInt();
            item.name = query.value(1).toString();
            item.category = query.value(2).toString();
            item.calories = query.value(3).toInt();
            item.pricePer100g = query.value(4).toDouble();
            item.imageData = query.value(5).toByteArray();
            item.imageFormat = query.value(6).toString();
            list.append(item);
        }

        return list;
    }

    QVector<Ingredient> DatabaseManager::getIngredientsByCategory(const QString& category) const {
        QVector<Ingredient> list;
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return list;

        QSqlQuery query(db);
        query.prepare(R"(
            SELECT id, name, category, calories, price_per_100g, image_data, image_format
            FROM ingredients
            WHERE category = :category
            ORDER BY name ASC;
        )");
        query.bindValue(":category", category);

        if (!query.exec()) {
            qCritical() << "[DB Error] Failed to fetch ingredients by category:" << query.lastError().text();
            return list;
        }

        while (query.next()) {
            Ingredient item;
            item.id = query.value(0).toInt();
            item.name = query.value(1).toString();
            item.category = query.value(2).toString();
            item.calories = query.value(3).toInt();
            item.pricePer100g = query.value(4).toDouble();
            item.imageData = query.value(5).toByteArray();
            item.imageFormat = query.value(6).toString();
            list.append(item);
        }

        return list;
    }

    int DatabaseManager::addIngredient(const Ingredient& ingredient) {
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return -1;

        QSqlQuery query(db);
        query.prepare(R"(
            INSERT INTO ingredients (name, category, calories, price_per_100g, image_data, image_format)
            VALUES (:name, :category, :calories, :price, :image_data, :image_format)
            RETURNING id;
        )");

        query.bindValue(":name", ingredient.name);
        query.bindValue(":category", ingredient.category);
        query.bindValue(":calories", ingredient.calories);
        query.bindValue(":price", ingredient.pricePer100g);
        // Корректная передача NULL, если картинка не прикреплена
        query.bindValue(":image_data", ingredient.imageData.isEmpty() ? QVariant(QMetaType(QMetaType::QByteArray)) : ingredient.imageData);
        query.bindValue(":image_format", ingredient.imageFormat.isEmpty() ? QVariant(QMetaType(QMetaType::QString)) : ingredient.imageFormat);

        if (!query.exec() || !query.next()) {
            qCritical() << "[DB Error] Failed to insert ingredient:" << query.lastError().text();
            return -1;
        }

        int newId = query.value(0).toInt();
        qInfo() << "[DB] Added ingredient:" << ingredient.name << "(ID:" << newId << ")";
        return newId;
    }

    bool DatabaseManager::updateIngredient(const Ingredient& ingredient) {
        if (ingredient.id < 0) return false;

        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return false;

        QSqlQuery query(db);
        query.prepare(R"(
            UPDATE ingredients
            SET name = :name,
                category = :category,
                calories = :calories,
                price_per_100g = :price,
                image_data = :image_data,
                image_format = :image_format
            WHERE id = :id;
        )");

        query.bindValue(":id", ingredient.id);
        query.bindValue(":name", ingredient.name);
        query.bindValue(":category", ingredient.category);
        query.bindValue(":calories", ingredient.calories);
        query.bindValue(":price", ingredient.pricePer100g);
        query.bindValue(":image_data", ingredient.imageData.isEmpty() ? QVariant(QMetaType(QMetaType::QByteArray)) : ingredient.imageData);
        query.bindValue(":image_format", ingredient.imageFormat.isEmpty() ? QVariant(QMetaType(QMetaType::QString)) : ingredient.imageFormat);

        if (!query.exec()) {
            qCritical() << "[DB Error] Failed to update ingredient ID" << ingredient.id << ":" << query.lastError().text();
            return false;
        }

        qInfo() << "[DB] Updated ingredient ID:" << ingredient.id;
        return true;
    }

    bool DatabaseManager::deleteIngredient(int ingredientId) {
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return false;

        QSqlQuery query(db);
        query.prepare("DELETE FROM ingredients WHERE id = :id;");
        query.bindValue(":id", ingredientId);

        if (!query.exec()) {
            // Сработает, если ингредиент привязан к обеду (ON DELETE RESTRICT)
            qWarning() << "[DB Warn] Cannot delete ingredient ID" << ingredientId << ":" << query.lastError().text();
            return false;
        }

        qInfo() << "[DB] Deleted ingredient ID:" << ingredientId;
        return query.numRowsAffected() > 0;
    }

    QVector<LunchItem> DatabaseManager::getItemsForTemplate(int templateId) const {
        QVector<LunchItem> items;
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return items;

        QSqlQuery query(db);
        query.prepare(R"(
            SELECT i.id, i.name, i.category, i.calories, i.price_per_100g,
                   i.image_data, i.image_format, ti.quantity_grams
            FROM template_ingredients ti
            JOIN ingredients i ON ti.ingredient_id = i.id
            WHERE ti.template_id = :template_id
            ORDER BY i.category ASC, i.name ASC;
        )");
        query.bindValue(":template_id", templateId);

        if (!query.exec()) {
            qCritical() << "[DB Error] Failed to fetch items for template ID" << templateId << ":" << query.lastError().text();
            return items;
        }

        while (query.next()) {
            LunchItem lunchItem;
            lunchItem.ingredient.id = query.value(0).toInt();
            lunchItem.ingredient.name = query.value(1).toString();
            lunchItem.ingredient.category = query.value(2).toString();
            lunchItem.ingredient.calories = query.value(3).toInt();
            lunchItem.ingredient.pricePer100g = query.value(4).toDouble();
            lunchItem.ingredient.imageData = query.value(5).toByteArray();
            lunchItem.ingredient.imageFormat = query.value(6).toString();
            lunchItem.quantityGrams = query.value(7).toInt();
            items.append(lunchItem);
        }

        return items;
    }

    QVector<LunchTemplate> DatabaseManager::getAllLunchTemplates() const {
        QVector<LunchTemplate> templates;
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return templates;

        QSqlQuery query(db);
        const QString sql = R"(
            SELECT id, title, description, total_price, created_at
            FROM lunch_templates
            ORDER BY created_at DESC;
        )";

        if (!query.exec(sql)) {
            qCritical() << "[DB Error] Failed to fetch lunch templates:" << query.lastError().text();
            return templates;
        }

        while (query.next()) {
            LunchTemplate tpl;
            tpl.id = query.value(0).toInt();
            tpl.title = query.value(1).toString();
            tpl.description = query.value(2).toString();
            tpl.totalPrice = query.value(3).toDouble();
            tpl.createdAt = query.value(4).toDateTime();
            // Подгружаем состав каждого обеда
            tpl.items = getItemsForTemplate(tpl.id);
            templates.append(tpl);
        }

        return templates;
    }

    std::optional<LunchTemplate> DatabaseManager::getLunchTemplateById(int templateId) const {
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return std::nullopt;

        QSqlQuery query(db);
        query.prepare(R"(
            SELECT id, title, description, total_price, created_at
            FROM lunch_templates
            WHERE id = :id;
        )");
        query.bindValue(":id", templateId);

        if (!query.exec() || !query.next()) {
            return std::nullopt;
        }

        LunchTemplate tpl;
        tpl.id = query.value(0).toInt();
        tpl.title = query.value(1).toString();
        tpl.description = query.value(2).toString();
        tpl.totalPrice = query.value(3).toDouble();
        tpl.createdAt = query.value(4).toDateTime();
        tpl.items = getItemsForTemplate(tpl.id);

        return tpl;
    }

    bool DatabaseManager::insertTemplateItems(QSqlQuery& query, int templateId, const QVector<LunchItem>& items) {
        query.prepare(R"(
            INSERT INTO template_ingredients (template_id, ingredient_id, quantity_grams)
            VALUES (:template_id, :ingredient_id, :quantity_grams);
        )");

        for (const auto& item : items) {
            if (item.ingredient.id < 0) {
                qCritical() << "[DB Error] Cannot link ingredient with invalid ID (-1)";
                return false;
            }
            query.bindValue(":template_id", templateId);
            query.bindValue(":ingredient_id", item.ingredient.id);
            query.bindValue(":quantity_grams", item.quantityGrams);

            if (!query.exec()) {
                qCritical() << "[DB Error] Failed to insert template item:" << query.lastError().text();
                return false;
            }
        }
        return true;
    }

    int DatabaseManager::addLunchTemplate(const LunchTemplate& lunch) {
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return -1;

        if (!db.transaction()) {
            qCritical() << "[DB Error] Failed to start transaction:" << db.lastError().text();
            return -1;
        }

        QSqlQuery query(db);
        query.prepare(R"(
            INSERT INTO lunch_templates (title, description, total_price)
            VALUES (:title, :description, :total_price)
            RETURNING id;
        )");
        query.bindValue(":title", lunch.title);
        query.bindValue(":description", lunch.description);
        query.bindValue(":total_price", lunch.totalPrice);

        if (!query.exec() || !query.next()) {
            qCritical() << "[DB Error] Failed to insert lunch template:" << query.lastError().text();
            db.rollback();
            return -1;
        }

        int newTemplateId = query.value(0).toInt();

        // Сохраняем все ингредиенты, входящие в этот обед
        if (!insertTemplateItems(query, newTemplateId, lunch.items)) {
            db.rollback();
            return -1;
        }

        if (!db.commit()) {
            qCritical() << "[DB Error] Failed to commit lunch template transaction:" << db.lastError().text();
            db.rollback();
            return -1;
        }

        qInfo() << "[DB] Created lunch template:" << lunch.title << "(ID:" << newTemplateId << ")";
        return newTemplateId;
    }

    bool DatabaseManager::updateLunchTemplate(const LunchTemplate& lunch) {
        if (lunch.id < 0) return false;

        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return false;

        if (!db.transaction()) {
            qCritical() << "[DB Error] Failed to start transaction for update:" << db.lastError().text();
            return false;
        }

        QSqlQuery query(db);
        query.prepare(R"(
            UPDATE lunch_templates
            SET title = :title,
                description = :description,
                total_price = :total_price
            WHERE id = :id;
        )");
        query.bindValue(":id", lunch.id);
        query.bindValue(":title", lunch.title);
        query.bindValue(":description", lunch.description);
        query.bindValue(":total_price", lunch.totalPrice);

        if (!query.exec()) {
            qCritical() << "[DB Error] Failed to update lunch template:" << query.lastError().text();
            db.rollback();
            return false;
        }

        // Очищаем старый состав и записываем обновленный
        query.prepare("DELETE FROM template_ingredients WHERE template_id = :id;");
        query.bindValue(":id", lunch.id);
        if (!query.exec()) {
            qCritical() << "[DB Error] Failed to clear old template items:" << query.lastError().text();
            db.rollback();
            return false;
        }

        if (!insertTemplateItems(query, lunch.id, lunch.items)) {
            db.rollback();
            return false;
        }

        if (!db.commit()) {
            qCritical() << "[DB Error] Failed to commit update transaction:" << db.lastError().text();
            db.rollback();
            return false;
        }

        qInfo() << "[DB] Updated lunch template ID:" << lunch.id;
        return true;
    }

    bool DatabaseManager::deleteLunchTemplate(int templateId) {
        QSqlDatabase db = getDatabase();
        if (!db.isOpen()) return false;

        QSqlQuery query(db);
        query.prepare("DELETE FROM lunch_templates WHERE id = :id;");
        query.bindValue(":id", templateId);

        if (!query.exec()) {
            qCritical() << "[DB Error] Failed to delete lunch template ID" << templateId << ":" << query.lastError().text();
            return false;
        }

        qInfo() << "[DB] Deleted lunch template ID:" << templateId;
        return query.numRowsAffected() > 0;
    }

}