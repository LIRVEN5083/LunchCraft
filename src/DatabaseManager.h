#pragma once

#include "core.h"
#include "Models.h"
#include <QSqlDatabase>
#include <optional>

namespace LunchCraft {

    class DatabaseManager {
    public:
        explicit DatabaseManager(const QString& connectionName = DB_CONNECTION_NAME);

        // Проверка активности соединения с БД
        bool isConnected() const;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // Управление ингредиентами (ingredients)

        // Получить все ингредиенты (сортировка по категории и названию)
        QVector<Ingredient> getAllIngredients() const;

        // Получить ингредиенты конкретной категории
        QVector<Ingredient> getIngredientsByCategory(const QString& category) const;

        // Добавить новый ингредиент (возвращает ID созданной записи или -1 при ошибке)
        int addIngredient(const Ingredient& ingredient);

        // Обновить существующий ингредиент по его ID
        bool updateIngredient(const Ingredient& ingredient);

        // Удалить ингредиент (вернет false, если он используется в каком-либо обеде)
        bool deleteIngredient(int ingredientId);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // Управление комплексными обедами (lunch_templates)

        // Получить все обеды вместе с полным списком их ингредиентов
        QVector<LunchTemplate> getAllLunchTemplates() const;

        // Получить один обед по ID вместе с составом
        std::optional<LunchTemplate> getLunchTemplateById(int templateId) const;

        // Создать новый обед и сохранить его состав (транзакционно, возвращает ID или -1)
        int addLunchTemplate(const LunchTemplate& lunch);

        // Обновить данные обеда и перезаписать его состав (транзакционно)
        bool updateLunchTemplate(const LunchTemplate& lunch);

        // Удалить обед (состав в template_ingredients удалится автоматически через ON DELETE CASCADE)
        bool deleteLunchTemplate(int templateId);

    private:
        QString m_connectionName;

        // Вспомогательный метод для получения активного объекта БД
        QSqlDatabase getDatabase() const;

        // Загружает список позиций (ингредиент + граммовка) для конкретного обеда
        QVector<LunchItem> getItemsForTemplate(int templateId) const;

        // Записывает список позиций в template_ingredients (вызывается внутри транзакции)
        bool insertTemplateItems(QSqlQuery& query, int templateId, const QVector<LunchItem>& items);
    };

}
