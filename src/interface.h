#pragma once

#include <QMainWindow>
#include <QTabWidget>
#include <QListWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include "core.h"
#include "Models.h"
#include "DatabaseManager.h"

namespace LunchCraft {

    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        // Передаем ссылку на менеджер БД извне (Dependency Injection)
        explicit MainWindow(DatabaseManager& dbManager, QWidget* parent = nullptr);
        ~MainWindow() override = default;

    private slots:
        // --- Слоты вкладки "Конструктор обедов" ---
        void onCategoryFilterChanged(const QString& category);
        void onAddIngredientToLunch();
        void onRemoveItemFromLunch();
        void onLunchItemWeightChanged(int row, int column);
        void onSaveLunchClicked();
        void onClearLunchForm();
        void onSavedLunchSelected();
        void onDeleteSavedLunch();

        // --- Слоты вкладки "Справочник ингредиентов" ---
        void onSelectImageClicked();
        void onSaveIngredientClicked();
        void onClearIngredientForm();
        void onIngredientTableSelected();
        void onDeleteIngredientClicked();

    private:
        DatabaseManager& m_db;

        // Текущее состояние редактируемых сущностей
        int m_editingLunchId = -1;
        QVector<LunchItem> m_currentLunchItems;
        QVector<Ingredient> m_cachedIngredients;
        QVector<LunchTemplate> m_cachedLunches;

        int m_editingIngredientId = -1;
        QByteArray m_currentImageData;
        QString m_currentImageFormat;

        // --- Виджеты интерфейса ---
        QTabWidget* m_tabs = nullptr;

        // Вкладка 1: Конструктор обедов
        QComboBox* m_categoryFilterCombo = nullptr;
        QListWidget* m_availableIngredientsList = nullptr;
        QSpinBox* m_addWeightSpin = nullptr;

        QLineEdit* m_lunchTitleEdit = nullptr;
        QTextEdit* m_lunchDescEdit = nullptr;
        QTableWidget* m_lunchCompositionTable = nullptr;
        QLabel* m_totalCaloriesLabel = nullptr;
        QLabel* m_calculatedCostLabel = nullptr;
        QDoubleSpinBox* m_finalPriceSpin = nullptr;
        QPushButton* m_saveLunchBtn = nullptr;

        QLineEdit* m_savedLunchSearchEdit = nullptr;
        QListWidget* m_savedLunchesList = nullptr;


        // Вкладка 2: Справочник ингредиентов
        QTableWidget* m_ingredientsTable = nullptr;
        QLineEdit* m_ingNameEdit = nullptr;
        QComboBox* m_ingCategoryCombo = nullptr;
        QSpinBox* m_ingCaloriesSpin = nullptr;
        QDoubleSpinBox* m_ingPriceSpin = nullptr;
        QLabel* m_ingImagePreview = nullptr;
        QPushButton* m_saveIngBtn = nullptr;

        // Методы построения UI и обновления данных
        void setupUi();
        QWidget* createConstructorTab();
        QWidget* createIngredientsTab();
        void applyDarkModernStyle();
        void applyLightBlueStyle();

        void onSavedLunchSearchChanged(const QString& text);

        void refreshAllData();
        void refreshAvailableIngredientsList();
        void refreshLunchCompositionTable();
        void recalculateLunchTotals();
        void refreshSavedLunchesList();
        void refreshIngredientsTable();

        static QPixmap pixmapFromBytes(const QByteArray& data, const QSize& targetSize);
    };

}
