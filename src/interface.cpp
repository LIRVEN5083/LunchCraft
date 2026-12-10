#include "interface.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QBuffer>
#include <QFileInfo>
#include <QImageReader>

namespace LunchCraft {

    MainWindow::MainWindow(DatabaseManager& dbManager, QWidget* parent)
        : QMainWindow(parent), m_db(dbManager) {
        setupUi();
        applyLightBlueStyle();
        refreshAllData();
    }

    void MainWindow::setupUi() {
        setWindowTitle(APP_NAME + " — Конструктор комплексных обедов");
        resize(1280, 780);

        m_tabs = new QTabWidget(this);
        m_tabs->addTab(createConstructorTab(), "Конструктор обедов");
        m_tabs->addTab(createIngredientsTab(), "Справочник ингредиентов");
        m_availableIngredientsList->setFocusPolicy(Qt::NoFocus);
        m_savedLunchesList->setFocusPolicy(Qt::NoFocus);
        m_lunchCompositionTable->setFocusPolicy(Qt::NoFocus);
        m_ingredientsTable->setFocusPolicy(Qt::NoFocus);
        m_tabs->setFocusPolicy(Qt::NoFocus);


        setCentralWidget(m_tabs);
    }

    QWidget* MainWindow::createConstructorTab() {
        auto* tab = new QWidget(this);
        auto* mainLayout = new QHBoxLayout(tab);
        mainLayout->setSpacing(12);

        // ==========================================
        // 1. Левая панель: Доступные ингредиенты
        // ==========================================
        auto* leftGroup = new QGroupBox("Доступные ингредиенты", tab);
        auto* leftLayout = new QVBoxLayout(leftGroup);

        m_categoryFilterCombo = new QComboBox(leftGroup);
        m_categoryFilterCombo->addItems({ "Все категории", "Мясо", "Гарнир", "Овощи", "Суп", "Соус", "Напиток", "Другое" });
        connect(m_categoryFilterCombo, &QComboBox::currentTextChanged, this, &MainWindow::onCategoryFilterChanged);

        m_availableIngredientsList = new QListWidget(leftGroup);
        m_availableIngredientsList->setIconSize(QSize(40, 40));

        auto* addControlsLayout = new QHBoxLayout();
        m_addWeightSpin = new QSpinBox(leftGroup);
        m_addWeightSpin->setRange(10, 2000);
        m_addWeightSpin->setSingleStep(10);
        m_addWeightSpin->setValue(150);
        m_addWeightSpin->setSuffix(" г");

        auto* addToLunchBtn = new QPushButton("Добавить в обед ->", leftGroup);
        connect(addToLunchBtn, &QPushButton::clicked, this, &MainWindow::onAddIngredientToLunch);
        connect(m_availableIngredientsList, &QListWidget::itemDoubleClicked, this, &MainWindow::onAddIngredientToLunch);

        addControlsLayout->addWidget(new QLabel("Порция:", leftGroup));
        addControlsLayout->addWidget(m_addWeightSpin);
        addControlsLayout->addWidget(addToLunchBtn);

        leftLayout->addWidget(m_categoryFilterCombo);
        leftLayout->addWidget(m_availableIngredientsList);
        leftLayout->addLayout(addControlsLayout);

        // ==========================================
        // 2. Центральная панель: Сборка обеда
        // ==========================================
        auto* centerGroup = new QGroupBox("Состав комплексного обеда", tab);
        auto* centerLayout = new QVBoxLayout(centerGroup);

        auto* metaForm = new QFormLayout();
        m_lunchTitleEdit = new QLineEdit(centerGroup);
        m_lunchTitleEdit->setPlaceholderText("Например: Бизнес-ланч №1 (Курица с рисом)");

        m_lunchDescEdit = new QTextEdit(centerGroup);
        m_lunchDescEdit->setPlaceholderText("Краткое описание или примечание для кухни...");
        m_lunchDescEdit->setMaximumHeight(65);

        metaForm->addRow("Название:", m_lunchTitleEdit);
        metaForm->addRow("Описание:", m_lunchDescEdit);

        m_lunchCompositionTable = new QTableWidget(0, 5, centerGroup);
        m_lunchCompositionTable->setHorizontalHeaderLabels({ "Ингредиент", "Категория", "Вес (г)", "Ккал", "Цена (₽)" });
        m_lunchCompositionTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        m_lunchCompositionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        connect(m_lunchCompositionTable, &QTableWidget::cellChanged, this, &MainWindow::onLunchItemWeightChanged);

        auto* removeBtn = new QPushButton("Убрать выбранный ингредиент", centerGroup);
        connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveItemFromLunch);

        // Панель итогов
        auto* totalsBox = new QGroupBox("Итоговые показатели", centerGroup);
        auto* totalsLayout = new QFormLayout(totalsBox);

        m_totalCaloriesLabel = new QLabel("0 ккал", totalsBox);
        m_calculatedCostLabel = new QLabel("0.00 ₽", totalsBox);

        m_finalPriceSpin = new QDoubleSpinBox(totalsBox);
        m_finalPriceSpin->setRange(0.0, 100000.0);
        m_finalPriceSpin->setDecimals(2);
        m_finalPriceSpin->setSuffix(" ₽");

        totalsLayout->addRow("Калорийность:", m_totalCaloriesLabel);
        totalsLayout->addRow("Расчетная себестоимость:", m_calculatedCostLabel);
        totalsLayout->addRow("Итоговая цена продажи:", m_finalPriceSpin);

        auto* actionBtnsLayout = new QHBoxLayout();
        m_saveLunchBtn = new QPushButton("Сохранить обед", centerGroup);
        m_saveLunchBtn->setObjectName("PrimaryButton");
        auto* clearLunchBtn = new QPushButton("Новый обед (Очистить)", centerGroup);

        connect(m_saveLunchBtn, &QPushButton::clicked, this, &MainWindow::onSaveLunchClicked);
        connect(clearLunchBtn, &QPushButton::clicked, this, &MainWindow::onClearLunchForm);

        actionBtnsLayout->addWidget(clearLunchBtn);
        actionBtnsLayout->addWidget(m_saveLunchBtn);

        centerLayout->addLayout(metaForm);
        centerLayout->addWidget(m_lunchCompositionTable);
        centerLayout->addWidget(removeBtn);
        centerLayout->addWidget(totalsBox);
        centerLayout->addLayout(actionBtnsLayout);

        // ==========================================
        // 3. Правая панель: Сохраненные обеды (с поиском)
        // ==========================================
        auto* rightGroup = new QGroupBox("Сохраненные обеды в БД", tab);
        auto* rightLayout = new QVBoxLayout(rightGroup);

        m_savedLunchSearchEdit = new QLineEdit(rightGroup);
        m_savedLunchSearchEdit->setPlaceholderText("Поиск обеда по названию...");
        m_savedLunchSearchEdit->setClearButtonEnabled(true);
        connect(m_savedLunchSearchEdit, &QLineEdit::textChanged, this, &MainWindow::onSavedLunchSearchChanged);

        m_savedLunchesList = new QListWidget(rightGroup);
        connect(m_savedLunchesList, &QListWidget::itemSelectionChanged, this, &MainWindow::onSavedLunchSelected);

        auto* deleteLunchBtn = new QPushButton("Удалить выбранный обед", rightGroup);
        deleteLunchBtn->setObjectName("DangerButton");
        connect(deleteLunchBtn, &QPushButton::clicked, this, &MainWindow::onDeleteSavedLunch);

        rightLayout->addWidget(m_savedLunchSearchEdit);
        rightLayout->addWidget(m_savedLunchesList);
        rightLayout->addWidget(deleteLunchBtn);

        mainLayout->addWidget(leftGroup, 3);
        mainLayout->addWidget(centerGroup, 5);
        mainLayout->addWidget(rightGroup, 3);

        return tab;
    }

    QWidget* MainWindow::createIngredientsTab()
    {
        auto* tab = new QWidget(this);
        auto* mainLayout = new QHBoxLayout(tab);
        mainLayout->setSpacing(12);

        // ==========================================
        // Левая часть: Таблица всех ингредиентов
        // ==========================================
        auto* tableGroup = new QGroupBox("База ингредиентов", tab);
        auto* tableLayout = new QVBoxLayout(tableGroup);

        m_ingredientsTable = new QTableWidget(0, 6, tableGroup);
        m_ingredientsTable->setHorizontalHeaderLabels({ "ID", "Фото", "Название", "Категория", "Ккал / 100г", "Цена / 100г" });
        m_ingredientsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
        m_ingredientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_ingredientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
        m_ingredientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_ingredientsTable->setIconSize(QSize(44, 44));
        m_ingredientsTable->verticalHeader()->setDefaultSectionSize(50);

        connect(m_ingredientsTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::onIngredientTableSelected);

        auto* deleteIngBtn = new QPushButton("Удалить выбранный ингредиент", tableGroup);
        deleteIngBtn->setObjectName("DangerButton");
        connect(deleteIngBtn, &QPushButton::clicked, this, &MainWindow::onDeleteIngredientClicked);

        tableLayout->addWidget(m_ingredientsTable);
        tableLayout->addWidget(deleteIngBtn);

        // ==========================================
        // Правая часть: Форма добавления / редактирования
        // ==========================================
        auto* formGroup = new QGroupBox("Карточка ингредиента", tab);
        auto* formLayout = new QVBoxLayout(formGroup);

        auto* fieldsLayout = new QFormLayout();
        m_ingNameEdit = new QLineEdit(formGroup);
        m_ingNameEdit->setPlaceholderText("Например: Куриная грудка гриль");

        m_ingCategoryCombo = new QComboBox(formGroup);
        m_ingCategoryCombo->addItems({ "Мясо", "Гарнир", "Овощи", "Суп", "Соус", "Напиток", "Другое" });

        m_ingCaloriesSpin = new QSpinBox(formGroup);
        m_ingCaloriesSpin->setRange(0, 5000);
        m_ingCaloriesSpin->setSuffix(" ккал");

        m_ingPriceSpin = new QDoubleSpinBox(formGroup);
        m_ingPriceSpin->setRange(0.0, 50000.0);
        m_ingPriceSpin->setDecimals(2);
        m_ingPriceSpin->setSuffix(" ₽");

        fieldsLayout->addRow("Название:", m_ingNameEdit);
        fieldsLayout->addRow("Категория:", m_ingCategoryCombo);
        fieldsLayout->addRow("Калории (100г):", m_ingCaloriesSpin);
        fieldsLayout->addRow("Цена (100г):", m_ingPriceSpin);

        // Блок превью картинки
        m_ingImagePreview = new QLabel("Нет изображения", formGroup);
        m_ingImagePreview->setFixedSize(180, 180);
        m_ingImagePreview->setAlignment(Qt::AlignCenter);
        m_ingImagePreview->setStyleSheet("border: 1px dashed #555; border-radius: 6px; color: #888;");

        auto* selectImgBtn = new QPushButton("Загрузить фото...", formGroup);
        connect(selectImgBtn, &QPushButton::clicked, this, &MainWindow::onSelectImageClicked);

        auto* btnRow = new QHBoxLayout();
        auto* clearIngBtn = new QPushButton("Сбросить форму", formGroup);
        m_saveIngBtn = new QPushButton("Добавить ингредиент", formGroup);
        m_saveIngBtn->setObjectName("PrimaryButton");
        connect(clearIngBtn, &QPushButton::clicked, this, &MainWindow::onClearIngredientForm);
        connect(m_saveIngBtn, &QPushButton::clicked, this, &MainWindow::onSaveIngredientClicked);
        btnRow->addWidget(clearIngBtn);
        btnRow->addWidget(m_saveIngBtn);
        formLayout->addLayout(fieldsLayout);
        formLayout->addWidget(m_ingImagePreview, 0, Qt::AlignCenter);
        formLayout->addWidget(selectImgBtn);
        formLayout->addStretch();
        formLayout->addLayout(btnRow);
        mainLayout->addWidget(tableGroup, 3);
        mainLayout->addWidget(formGroup, 2);

        return tab;
    }


    void MainWindow::refreshAllData() {
        m_cachedIngredients = m_db.getAllIngredients();
        m_cachedLunches = m_db.getAllLunchTemplates();

        refreshAvailableIngredientsList();
        refreshSavedLunchesList();
        refreshIngredientsTable();
    }

    void MainWindow::refreshAvailableIngredientsList() {
        m_availableIngredientsList->clear();
        QString filter = m_categoryFilterCombo->currentText();

        for (const auto& ing : m_cachedIngredients) {
            if (filter != "Все категории" && ing.category != filter) {
                continue;
            }

            QString label = QString("%1\n[%2 | %3 ккал | %4 ₽/100г]")
                                .arg(ing.name, ing.category)
                                .arg(ing.calories)
                                .arg(ing.pricePer100g, 0, 'f', 2);

            auto* item = new QListWidgetItem(label, m_availableIngredientsList);
            item->setData(Qt::UserRole, ing.id);

            QPixmap pix = pixmapFromBytes(ing.imageData, QSize(40, 40));
            if (!pix.isNull()) {
                item->setIcon(QIcon(pix));
            }
        }
    }

    void MainWindow::refreshLunchCompositionTable() {
        // Блокируем сигналы на время заполнения таблицы, чтобы не триггерить cellChanged
        m_lunchCompositionTable->blockSignals(true);
        m_lunchCompositionTable->setRowCount(m_currentLunchItems.size());

        for (int row = 0; row < m_currentLunchItems.size(); ++row) {
            const auto& item = m_currentLunchItems[row];
            double factor = item.quantityGrams / 100.0;
            int itemCals = static_cast<int>(item.ingredient.calories * factor);
            double itemPrice = item.ingredient.pricePer100g * factor;

            auto* nameItem = new QTableWidgetItem(item.ingredient.name);
            nameItem->setFlags(nameItem->flags() & ~Qt::ItemIsEditable);

            auto* catItem = new QTableWidgetItem(item.ingredient.category);
            catItem->setFlags(catItem->flags() & ~Qt::ItemIsEditable);

            // Ячейку веса оставляем редактируемой прямо в таблице
            auto* weightItem = new QTableWidgetItem(QString::number(item.quantityGrams));

            auto* calItem = new QTableWidgetItem(QString::number(itemCals));
            calItem->setFlags(calItem->flags() & ~Qt::ItemIsEditable);

            auto* priceItem = new QTableWidgetItem(QString::number(itemPrice, 'f', 2));
            priceItem->setFlags(priceItem->flags() & ~Qt::ItemIsEditable);

            m_lunchCompositionTable->setItem(row, 0, nameItem);
            m_lunchCompositionTable->setItem(row, 1, catItem);
            m_lunchCompositionTable->setItem(row, 2, weightItem);
            m_lunchCompositionTable->setItem(row, 3, calItem);
            m_lunchCompositionTable->setItem(row, 4, priceItem);
        }

        m_lunchCompositionTable->blockSignals(false);
        recalculateLunchTotals();
    }

    void MainWindow::recalculateLunchTotals() {
        int totalCals = 0;
        double calcPrice = 0.0;

        for (const auto& item : m_currentLunchItems) {
            double factor = item.quantityGrams / 100.0;
            totalCals += static_cast<int>(item.ingredient.calories * factor);
            calcPrice += item.ingredient.pricePer100g * factor;
        }

        m_totalCaloriesLabel->setText(QString("%1 ккал").arg(totalCals));
        m_calculatedCostLabel->setText(QString("%1 ₽").arg(calcPrice, 0, 'f', 2));

        // При сборке нового обеда автоматически подставляем расчетную цену в итоговое поле
        if (m_editingLunchId < 0) {
            m_finalPriceSpin->setValue(calcPrice);
        }
    }

    void MainWindow::onSavedLunchSearchChanged(const QString&) {
        refreshSavedLunchesList();
    }

    void MainWindow::refreshSavedLunchesList() {
        m_savedLunchesList->clear();
        QString searchQuery = m_savedLunchSearchEdit ? m_savedLunchSearchEdit->text().trimmed() : QString();

        for (const auto& tpl : m_cachedLunches) {
            // Фильтрация по названию без учета регистра
            if (!searchQuery.isEmpty() && !tpl.title.contains(searchQuery, Qt::CaseInsensitive)) {
                continue;
            }

            QString text = QString("%1 — %2 ₽ (%3 поз.)")
                               .arg(tpl.title)
                               .arg(tpl.totalPrice, 0, 'f', 2)
                               .arg(tpl.items.size());
            auto* item = new QListWidgetItem(text, m_savedLunchesList);
            item->setData(Qt::UserRole, tpl.id);
        }
    }

    void MainWindow::refreshIngredientsTable() {
        m_ingredientsTable->setRowCount(m_cachedIngredients.size());

        for (int row = 0; row < m_cachedIngredients.size(); ++row) {
            const auto& ing = m_cachedIngredients[row];

            m_ingredientsTable->setItem(row, 0, new QTableWidgetItem(QString::number(ing.id)));

            auto* imgItem = new QTableWidgetItem();
            QPixmap pix = pixmapFromBytes(ing.imageData, QSize(44, 44));
            if (!pix.isNull()) {
                imgItem->setIcon(QIcon(pix));
            }
            m_ingredientsTable->setItem(row, 1, imgItem);

            m_ingredientsTable->setItem(row, 2, new QTableWidgetItem(ing.name));
            m_ingredientsTable->setItem(row, 3, new QTableWidgetItem(ing.category));
            m_ingredientsTable->setItem(row, 4, new QTableWidgetItem(QString::number(ing.calories)));
            m_ingredientsTable->setItem(row, 5, new QTableWidgetItem(QString::number(ing.pricePer100g, 'f', 2) + " ₽"));
        }
    }

    // ==========================================
    // Слоты конструктора обедов
    // ==========================================

    void MainWindow::onCategoryFilterChanged(const QString&) {
        refreshAvailableIngredientsList();
    }

    void MainWindow::onAddIngredientToLunch() {
        auto* selectedItem = m_availableIngredientsList->currentItem();
        if (!selectedItem) return;

        int ingId = selectedItem->data(Qt::UserRole).toInt();
        int addGrams = m_addWeightSpin->value();

        // Если ингредиент уже есть в обеде — просто прибавляем граммовку
        for (auto& existing : m_currentLunchItems) {
            if (existing.ingredient.id == ingId) {
                existing.quantityGrams += addGrams;
                refreshLunchCompositionTable();
                return;
            }
        }

        // Иначе ищем его в кэше и добавляем новой строкой
        for (const auto& ing : m_cachedIngredients) {
            if (ing.id == ingId) {
                m_currentLunchItems.append({ ing, addGrams });
                refreshLunchCompositionTable();
                break;
            }
        }
    }

    void MainWindow::onRemoveItemFromLunch() {
        int row = m_lunchCompositionTable->currentRow();
        if (row >= 0 && row < m_currentLunchItems.size()) {
            m_currentLunchItems.removeAt(row);
            refreshLunchCompositionTable();
        }
    }

    void MainWindow::onLunchItemWeightChanged(int row, int column) {
        if (column != 2 || row < 0 || row >= m_currentLunchItems.size()) return;

        bool ok = false;
        int newWeight = m_lunchCompositionTable->item(row, 2)->text().toInt(&ok);
        if (ok && newWeight > 0) {
            m_currentLunchItems[row].quantityGrams = newWeight;
        }
        refreshLunchCompositionTable();
    }

    void MainWindow::onSaveLunchClicked() {
        QString title = m_lunchTitleEdit->text().trimmed();
        if (title.isEmpty()) {
            QMessageBox::warning(this, "Проверка данных", "Укажите название комплексного обеда.");
            return;
        }
        if (m_currentLunchItems.isEmpty()) {
            QMessageBox::warning(this, "Проверка данных", "Добавьте хотя бы один ингредиент в обед.");
            return;
        }

        LunchTemplate tpl;
        tpl.id = m_editingLunchId;
        tpl.title = title;
        tpl.description = m_lunchDescEdit->toPlainText().trimmed();
        tpl.totalPrice = m_finalPriceSpin->value();
        tpl.items = m_currentLunchItems;

        if (m_editingLunchId < 0) {
            int newId = m_db.addLunchTemplate(tpl);
            if (newId < 0) {
                QMessageBox::critical(this, "Ошибка БД", "Не удалось сохранить комплексный обед.");
                return;
            }
            QMessageBox::information(this, "Готово", "Комплексный обед успешно создан.");
        } else {
            if (!m_db.updateLunchTemplate(tpl)) {
                QMessageBox::critical(this, "Ошибка БД", "Не удалось обновить комплексный обед.");
                return;
            }
            QMessageBox::information(this, "Готово", "Изменения в обеде сохранены.");
        }

        onClearLunchForm();
        refreshAllData();
    }

    void MainWindow::onClearLunchForm() {
        m_editingLunchId = -1;
        m_lunchTitleEdit->clear();
        m_lunchDescEdit->clear();
        m_currentLunchItems.clear();
        m_finalPriceSpin->setValue(0.0);
        m_saveLunchBtn->setText("Сохранить обед");
        m_savedLunchesList->clearSelection();
        refreshLunchCompositionTable();
    }

    void MainWindow::onSavedLunchSelected() {
        auto* item = m_savedLunchesList->currentItem();
        if (!item) return;

        int tplId = item->data(Qt::UserRole).toInt();
        auto optLunch = m_db.getLunchTemplateById(tplId);
        if (!optLunch.has_value()) return;

        m_editingLunchId = optLunch->id;
        m_lunchTitleEdit->setText(optLunch->title);
        m_lunchDescEdit->setPlainText(optLunch->description);
        m_currentLunchItems = optLunch->items;
        m_finalPriceSpin->setValue(optLunch->totalPrice);
        m_saveLunchBtn->setText("Обновить обед");

        refreshLunchCompositionTable();
    }

    void MainWindow::onDeleteSavedLunch() {
        auto* item = m_savedLunchesList->currentItem();
        if (!item) return;

        int tplId = item->data(Qt::UserRole).toInt();
        if (QMessageBox::question(this, "Подтверждение", "Удалить выбранный комплексный обед?") != QMessageBox::Yes) {
            return;
        }

        if (m_db.deleteLunchTemplate(tplId)) {
            onClearLunchForm();
            refreshAllData();
        } else {
            QMessageBox::critical(this, "Ошибка БД", "Не удалось удалить обед.");
        }
    }

    // ==========================================
    // Слоты справочника ингредиентов
    // ==========================================

    void MainWindow::onSelectImageClicked() {
        QString filePath = QFileDialog::getOpenFileName(
            this,
            "Выберите изображение ингредиента",
            "",
            "Изображения (*.png *.jpg *.jpeg *.bmp *.webp)"
        );

        if (filePath.isEmpty()) return;

        QImageReader reader(filePath);
        reader.setAutoTransform(true);
        QImage image = reader.read();

        if (image.isNull()) {
            QMessageBox::warning(
                this,
                "Ошибка файла",
                "Не удалось прочитать изображение:\n" + reader.errorString()
            );
            return;
        }

        // Масштабируем до 256x256 и конвертируем в PNG-байты для PostgreSQL (BYTEA)
        QImage scaled = image.scaled(256, 256, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        m_currentImageData.clear();
        QBuffer buffer(&m_currentImageData);
        buffer.open(QIODevice::WriteOnly);
        scaled.save(&buffer, "PNG");
        m_currentImageFormat = "PNG";

        m_ingImagePreview->setPixmap(
            QPixmap::fromImage(scaled).scaled(170, 170, Qt::KeepAspectRatio, Qt::SmoothTransformation)
        );
    }

    void MainWindow::onSaveIngredientClicked() {
        QString name = m_ingNameEdit->text().trimmed();
        if (name.isEmpty()) {
            QMessageBox::warning(this, "Проверка данных", "Введите название ингредиента.");
            return;
        }

        Ingredient ing;
        ing.id = m_editingIngredientId;
        ing.name = name;
        ing.category = m_ingCategoryCombo->currentText();
        ing.calories = m_ingCaloriesSpin->value();
        ing.pricePer100g = m_ingPriceSpin->value();
        ing.imageData = m_currentImageData;
        ing.imageFormat = m_currentImageFormat;

        if (m_editingIngredientId < 0) {
            if (m_db.addIngredient(ing) < 0) {
                QMessageBox::critical(this, "Ошибка БД", "Не удалось добавить ингредиент (возможно, такое название уже есть).");
                return;
            }
        } else {
            if (!m_db.updateIngredient(ing)) {
                QMessageBox::critical(this, "Ошибка БД", "Не удалось обновить ингредиент.");
                return;
            }
        }

        onClearIngredientForm();
        refreshAllData();
    }

    void MainWindow::onClearIngredientForm() {
        m_editingIngredientId = -1;
        m_ingNameEdit->clear();
        m_ingCategoryCombo->setCurrentIndex(0);
        m_ingCaloriesSpin->setValue(0);
        m_ingPriceSpin->setValue(0.0);
        m_currentImageData.clear();
        m_currentImageFormat.clear();
        m_ingImagePreview->clear();
        m_ingImagePreview->setText("Нет изображения");
        m_saveIngBtn->setText("Добавить ингредиент");
        m_ingredientsTable->clearSelection();
    }

    void MainWindow::onIngredientTableSelected() {
        int row = m_ingredientsTable->currentRow();
        if (row < 0 || row >= m_cachedIngredients.size()) return;

        const auto& ing = m_cachedIngredients[row];
        m_editingIngredientId = ing.id;
        m_ingNameEdit->setText(ing.name);
        m_ingCategoryCombo->setCurrentText(ing.category);
        m_ingCaloriesSpin->setValue(ing.calories);
        m_ingPriceSpin->setValue(ing.pricePer100g);
        m_currentImageData = ing.imageData;
        m_currentImageFormat = ing.imageFormat;

        QPixmap pix = pixmapFromBytes(ing.imageData, QSize(170, 170));
        if (!pix.isNull()) {
            m_ingImagePreview->setPixmap(pix);
        } else {
            m_ingImagePreview->clear();
            m_ingImagePreview->setText("Нет изображения");
        }

        m_saveIngBtn->setText("Сохранить изменения");
    }

    void MainWindow::onDeleteIngredientClicked() {
        int row = m_ingredientsTable->currentRow();
        if (row < 0 || row >= m_cachedIngredients.size()) return;

        const auto& ing = m_cachedIngredients[row];
        if (QMessageBox::question(this, "Подтверждение", QString("Удалить ингредиент «%1»?").arg(ing.name)) != QMessageBox::Yes) {
            return;
        }

        if (!m_db.deleteIngredient(ing.id)) {
            QMessageBox::warning(
                this,
                "Удаление невозможно",
                "Этот ингредиент используется в одном или нескольких комплексных обедах.\nСначала уберите его из состава обедов."
            );
            return;
        }

        onClearIngredientForm();
        refreshAllData();
    }

    QPixmap MainWindow::pixmapFromBytes(const QByteArray& data, const QSize& targetSize) {
        if (data.isEmpty()) return QPixmap();
        QPixmap pix;
        if (pix.loadFromData(data)) {
            return pix.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        return QPixmap();
    }

    void MainWindow::applyDarkModernStyle() {
        setStyleSheet(R"(
            QMainWindow, QWidget {
                background-color: #1e1f22;
                color: #e6e6e6;
                font-size: 13px;
            }
            QGroupBox {
                border: 1px solid #35373c;
                border-radius: 6px;
                margin-top: 10px;
                padding-top: 12px;
                font-weight: bold;
            }
            QGroupBox::title {
                subcontrol-origin: margin;
                left: 10px;
                padding: 0 5px;
                color: #b5bac1;
            }
            QLineEdit, QTextEdit, QComboBox, QSpinBox, QDoubleSpinBox, QListWidget, QTableWidget {
                background-color: #2b2d31;
                border: 1px solid #3f4147;
                border-radius: 4px;
                padding: 5px;
                color: #f2f3f5;
            }
            QHeaderView::section {
                background-color: #232428;
                color: #b5bac1;
                padding: 6px;
                border: 1px solid #35373c;
            }
            QPushButton {
                background-color: #383a40;
                border: 1px solid #4e5058;
                border-radius: 4px;
                padding: 7px 14px;
                color: #ffffff;
            }
            QPushButton:hover {
                background-color: #474a52;
            }
            QPushButton#PrimaryButton {
                background-color: #2d7d46;
                border-color: #3ba55c;
                font-weight: bold;
            }
            QPushButton#PrimaryButton:hover {
                background-color: #359152;
            }
            QPushButton#DangerButton {
                background-color: #9e2a2b;
                border-color: #da373c;
            }
            QPushButton#DangerButton:hover {
                background-color: #b83233;
            }
            QTabBar::tab {
                background-color: #2b2d31;
                padding: 9px 18px;
                border-top-left-radius: 5px;
                border-top-right-radius: 5px;
                margin-right: 2px;
            }
            QTabBar::tab:selected {
                background-color: #383a40;
                font-weight: bold;
                border-bottom: 2px solid #3ba55c;
            }
        )");
    }

    void MainWindow::applyLightBlueStyle() {
        setStyleSheet(R"(
            QMainWindow, QWidget {
                background-color: #f4f8fc;
                color: #1e293b;
                font-size: 13px;
            }
            QGroupBox {
                background-color: #ffffff;
                border: 1px solid #cbd5e1;
                border-radius: 8px;
                margin-top: 12px;
                padding-top: 14px;
                font-weight: bold;
            }
            QGroupBox::title {
                subcontrol-origin: margin;
                left: 12px;
                padding: 0 6px;
                color: #0284c7;
            }
            QLineEdit, QTextEdit, QComboBox, QSpinBox, QDoubleSpinBox, QListWidget, QTableWidget {
                background-color: #ffffff;
                border: 1px solid #cbd5e1;
                border-radius: 5px;
                padding: 5px 8px;
                color: #0f172a;
                selection-background-color: #bae6fd;
                selection-color: #0c4a6e;
            }
            QLineEdit:focus, QTextEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {
                border: 1px solid #0284c7;
            }
            QHeaderView::section {
                background-color: #e0f2fe;
                color: #0369a1;
                font-weight: bold;
                padding: 6px;
                border: 1px solid #bae6fd;
            }
            QPushButton {
                background-color: #e0f2fe;
                border: 1px solid #7dd3fc;
                border-radius: 5px;
                padding: 7px 14px;
                color: #0369a1;
                font-weight: 600;
            }
            QPushButton:hover {
                background-color: #bae6fd;
            }
            QPushButton#PrimaryButton {
                background-color: #0284c7;
                border-color: #0369a1;
                color: #ffffff;
                font-weight: bold;
            }
            QPushButton#PrimaryButton:hover {
                background-color: #0369a1;
            }
            QPushButton#DangerButton {
                background-color: #fee2e2;
                border-color: #fca5a5;
                color: #b91c1c;
            }
            QPushButton#DangerButton:hover {
                background-color: #fecaca;
            }
            QTabBar::tab {
                background-color: #e2e8f0;
                color: #475569;
                padding: 9px 18px;
                border-top-left-radius: 6px;
                border-top-right-radius: 6px;
                margin-right: 3px;
            }
            QTabBar::tab:selected {
                background-color: #ffffff;
                color: #0284c7;
                font-weight: bold;
                border-top: 2px solid #0284c7;
            }
            * {
                outline: none;
            }
            QListWidget::item, QTableWidget::item {
                padding: 4px;
                border: none;
            }
            QListWidget::item:selected, QTableWidget::item:selected {
                background-color: #bae6fd;
                color: #0c4a6e;
                border: none;
            }
            QPushButton:focus {
                outline: none;
            }
        )");
    }
}