#include "MainWindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include "CsvLoader.hpp"
#include "ExtractKey.hpp"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    SetupUi();
    OnAttributeChanged(0);  
}

void MainWindow::SetupUi() {
    auto* central = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(central);

    auto* top = new QHBoxLayout();
    fileCombo_ = new QComboBox(this);
    fileCombo_->addItems({"data/persons_500.csv",
                          "data/persons_1000.csv",
                          "data/persons_5000.csv"});
    loadBtn_ = new QPushButton("Загрузить", this);
    top->addWidget(new QLabel("Файл:", this));
    top->addWidget(fileCombo_);
    top->addWidget(loadBtn_);
    top->addStretch();
    mainLayout->addLayout(top);

    auto* splitter = new QSplitter(Qt::Horizontal, this);

    auto* leftWidget = new QWidget(splitter);
    SetupLeftPanel(leftWidget);

    auto* rightWidget = new QWidget(splitter);
    SetupRightPanel(rightWidget);

    splitter->addWidget(leftWidget);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);

    mainLayout->addWidget(splitter, 1);

    statusLabel_ = new QLabel("Готово", this);
    mainLayout->addWidget(statusLabel_);

    setCentralWidget(central);
    setWindowTitle("ЛР2 — Индексирование (BST)");
    resize(1100, 700);

    connect(loadBtn_, &QPushButton::clicked, this, &MainWindow::OnLoadCsv);
    connect(buildBtn_, &QPushButton::clicked, this, &MainWindow::OnBuildIndex);
    connect(searchBtn_, &QPushButton::clicked, this, &MainWindow::OnSearch);
}

void MainWindow::SetupLeftPanel(QWidget* parent) {
    auto* layout = new QVBoxLayout(parent);

    model_ = new PersonTableModel(this);
    personView_ = new QTableView(parent);
    personView_->setModel(model_);
    personView_->setAlternatingRowColors(true);
    personView_->horizontalHeader()->setStretchLastSection(true);
    personView_->setSelectionBehavior(QAbstractItemView::SelectRows);

    layout->addWidget(personView_, 1);
}

void MainWindow::SetupRightPanel(QWidget* parent) {
    auto* layout = new QVBoxLayout(parent);

    layout->addWidget(new QLabel("<b>Индекс</b>", parent));

    attrCombo_ = new QComboBox(parent);
    attrCombo_->addItem("ФИО полностью", "fullName");
    attrCombo_->addItem("Фамилия и инициалы", "fio");
    attrCombo_->addItem("Имя", "firstName");
    attrCombo_->addItem("Отчество", "middleName");
    attrCombo_->addItem("Фамилия", "lastName");
    attrCombo_->addItem("Год рождения", "birthYear");
    attrCombo_->addItem("Фамилия + год + имя", "(lastName,birthYear,firstName)");
    attrCombo_->addItem("ФИО + возраст на 2026", "(fullName,age)");
    layout->addWidget(new QLabel("Атрибут:", parent));
    layout->addWidget(attrCombo_);

    buildBtn_ = new QPushButton("Построить индекс", parent);
    layout->addWidget(buildBtn_);

    indexStatusLabel_ = new QLabel("Индекс: НЕ ПОСТРОЕН", parent);
    indexStatusLabel_->setStyleSheet("color: red; font-weight: bold;");
    layout->addWidget(indexStatusLabel_);

    layout->addSpacing(20);

    layout->addWidget(new QLabel("<b>Поиск по индексу</b>", parent));

    searchEdit_ = new QLineEdit(parent);
    searchEdit_->setPlaceholderText("Ключ для поиска...");
    layout->addWidget(searchEdit_);

    connect(searchEdit_, &QLineEdit::returnPressed, this, &MainWindow::OnSearch);

    searchBtn_ = new QPushButton("Найти", parent);
    layout->addWidget(searchBtn_);

    layout->addSpacing(15);
    layout->addWidget(new QLabel("<b>Поиск по диапазону</b>", parent));

    auto* rangeLayout = new QHBoxLayout();
    rangeLowEdit_ = new QLineEdit(parent);
    rangeLowEdit_->setPlaceholderText("От...");
    rangeHighEdit_ = new QLineEdit(parent);
    rangeHighEdit_->setPlaceholderText("До...");
    rangeBtn_ = new QPushButton("Найти", parent);
    rangeLayout->addWidget(rangeLowEdit_);
    rangeLayout->addWidget(rangeHighEdit_);
    rangeLayout->addWidget(rangeBtn_);
    layout->addLayout(rangeLayout);

    connect(rangeBtn_, &QPushButton::clicked, this, &MainWindow::OnSearchRange);
    connect(rangeLowEdit_, &QLineEdit::returnPressed, this, &MainWindow::OnSearchRange);
    connect(rangeHighEdit_, &QLineEdit::returnPressed, this, &MainWindow::OnSearchRange);

    layout->addWidget(new QLabel("<b>Результаты поиска:</b>", parent));
    searchResultList_ = new QListWidget(parent);
    searchResultList_->setMinimumHeight(200);
    layout->addWidget(searchResultList_);

    layout->addStretch();
    connect(attrCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::OnAttributeChanged);
}

void MainWindow::OnAttributeChanged(int) {
    searchEdit_->clear();
    rangeLowEdit_->clear();
    rangeHighEdit_->clear();
    searchResultList_->clear();

    QString attr = attrCombo_->currentData().toString();
    bool isNumeric = (attr == "birthYear" || attr == "(fullName,age)");

    if (isNumeric) {
        auto* v = new QIntValidator(0, 9999, this);
        searchEdit_->setValidator(v);
        rangeLowEdit_->setValidator(v);
        rangeHighEdit_->setValidator(v);
    } else {
        QRegularExpression regex("[А-Яа-яЁёA-Za-z\\s\\-]*");
        auto* v = new QRegularExpressionValidator(regex, this);
        searchEdit_->setValidator(v);
        rangeLowEdit_->setValidator(v);
        rangeHighEdit_->setValidator(v);
    }
}

void MainWindow::OnLoadCsv() {
    QString path = fileCombo_->currentText();
    if (path.isEmpty()) return;

    try {
        data_ = CsvLoader::Load(path.toStdString());
        model_->SetData(data_);
        indexBuilt_ = false;
        searchResultList_->clear();

        indexStatusLabel_->setText("Индекс: НЕ ПОСТРОЕН");
        indexStatusLabel_->setStyleSheet("color: red; font-weight: bold;");

        statusLabel_->setText(QString("Загружено: %1 записей из %2")
                              .arg(data_.GetCount()).arg(path));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка загрузки", e.what());
    }
}

void MainWindow::OnBuildIndex() {
    if (data_.GetCount() == 0) {
        QMessageBox::warning(this, "Ошибка", "Сначала загрузите CSV");
        return;
    }
    try {
        QString attr = attrCombo_->currentData().toString();

        ArraySequence<std::string> attrs;
        attrs.Append(attr.toStdString());

        indexer_.Build(data_, attrs, 2026);
        indexBuilt_ = true;

        indexStatusLabel_->setText("Индекс: ПОСТРОЕН");
        indexStatusLabel_->setStyleSheet("color: green; font-weight: bold;");

        statusLabel_->setText(QString("Индекс '%1' построен")
                              .arg(attrCombo_->currentText()));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка построения", e.what());
    }
}

void MainWindow::OnSearch() {
    if (!indexBuilt_) {
        QMessageBox::warning(this, "Ошибка", "Сначала постройте индекс");
        return;
    }
    QString key = searchEdit_->text().trimmed();
    if (key.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите ключ для поиска");
        return;
    }

    QString attr = attrCombo_->currentData().toString();
    bool isNumeric = (attr == "birthYear" || attr == "(fullName,age)");

    if (isNumeric) {
        bool ok = false;
        key.toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Ошибка", "Введите корректное число");
            return;
        }
    }

    try {
        auto* idx = indexer_.GetIndex(attr.toStdString());
        if (!idx) {
            QMessageBox::warning(this, "Ошибка", "Индекс не найден");
            return;
        }

        searchResultList_->clear();

        ArraySequence<int> result = idx->Get(key.toStdString());

        if (result.GetCount() == 0) {
            statusLabel_->setText(QString("Найдено: 0 человек по ключу '%1'").arg(key));
            QMessageBox::information(this, "Не найдено",
                QString("Ключ '%1' не найден по атрибуту '%2'")
                    .arg(key).arg(attrCombo_->currentText()));
            return;
        }

        for (int i = 0; i < result.GetCount(); ++i) {
            const Person& p = data_.Get(result.Get(i));
            QString text = QString("%1 (%2 г.р.)")
                .arg(QString::fromStdString(p.GetFullName()))
                .arg(p.GetBirthYear());
            searchResultList_->addItem(text);
        }
        statusLabel_->setText(QString("Найдено: %1 человек").arg(result.GetCount()));
    } catch (const std::out_of_range&) {
        statusLabel_->setText(QString("Найдено: 0 человек по ключу '%1'").arg(key));
        searchResultList_->clear();
        QMessageBox::information(this, "Не найдено",
            QString("Ключ '%1' не найден").arg(key));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка поиска", e.what());
    }
}

void MainWindow::OnSearchRange() {
    if (!indexBuilt_) {
        QMessageBox::warning(this, "Ошибка", "Сначала постройте индекс");
        return;
    }

    std::string low = rangeLowEdit_->text().trimmed().toStdString();
    std::string high = rangeHighEdit_->text().trimmed().toStdString();
    if (low.empty() || high.empty()) {
        QMessageBox::warning(this, "Ошибка", "Введите оба значения (От и До)");
        return;
    }

    QString attr = attrCombo_->currentData().toString();
    bool isNumeric = (attr == "birthYear" || attr == "(fullName,age)");

    if (isNumeric) {
        bool okLow = false, okHigh = false;
        QString::fromStdString(low).toInt(&okLow);
        QString::fromStdString(high).toInt(&okHigh);
        if (!okLow || !okHigh) {
            QMessageBox::warning(this, "Ошибка", "Введите числа (например, 1980 и 1990)");
            return;
        }
    }

    if (high < low) std::swap(low, high);

    try {
        auto* idx = indexer_.GetIndex(attr.toStdString());
        if (!idx) {
            QMessageBox::warning(this, "Ошибка", "Индекс не найден");
            return;
        }

        searchResultList_->clear();
        int count = 0;

        idx->GetRange(low, high,
            [&](const std::string&, const ArraySequence<int>& persons) {
                for (int i = 0; i < persons.GetCount(); ++i) {
                    const Person& p = data_.Get(persons.Get(i));
                    searchResultList_->addItem(QString("%1 (%2 г.р.)")
                        .arg(QString::fromStdString(p.GetFullName()))
                        .arg(p.GetBirthYear()));
                    ++count;
                }
            });

        if (count == 0) {
            statusLabel_->setText(QString("В диапазоне [%1; %2] никого не найдено")
                                  .arg(QString::fromStdString(low))
                                  .arg(QString::fromStdString(high)));
            QMessageBox::information(this, "Не найдено",
                QString("В диапазоне [%1; %2] нет людей")
                    .arg(QString::fromStdString(low))
                    .arg(QString::fromStdString(high)));
        } else {
            statusLabel_->setText(QString("Найдено в диапазоне [%1; %2]: %3 человек")
                                  .arg(QString::fromStdString(low))
                                  .arg(QString::fromStdString(high))
                                  .arg(count));
        }
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка поиска", e.what());
    }
}