#pragma once

#include "core.h"

namespace LunchCraft {

    // таблица ingredient
    struct Ingredient {
        int id = -1;
        QString name;
        QString category;       // Например: "Мясо", "Гарнир", "Соус", "Овощи"
        int calories = 0;       // Ккал на 100г
        double pricePer100g = 0.0; // Цена за 100г для расчета себестоимости
        QByteArray imageData;   // Бинарные данные картинки (BYTEA в PostgreSQL)
        QString imageFormat;    // Например: "PNG", "JPG"
    };

    // Количество ингридиента
    struct LunchItem {
        Ingredient ingredient;
        int quantityGrams = 100;
    };

    // Все блюдо
    struct LunchTemplate {
        int id = -1;
        QString title;
        QString description;
        double totalPrice = 0.0;        // Итоговая/утвержденная цена обеда
        QVector<LunchItem> items;       // Полный набор ингредиентов в этом обеде
        QDateTime createdAt;
    };

}
