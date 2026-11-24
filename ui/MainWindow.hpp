#pragma once

#include <QMainWindow>
#include <QTableView>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QSplitter>
#include <QSortFilterProxyModel>
#include <QListWidget>         
#include "PersonTableModel.hpp"
#include "PersonIndexer.hpp"
#include "ArraySequence.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void OnLoadCsv();
    void OnBuildIndex();
    void OnSearch();
    void OnSearchRange(); 
    void OnAttributeChanged(int index);

private:
    QTableView* personView_;
    PersonTableModel* model_;
    QSortFilterProxyModel* proxyModel_;

    QComboBox* fileCombo_;
    QPushButton* loadBtn_;
    QComboBox* attrCombo_;
    QPushButton* buildBtn_;
    QLabel* indexStatusLabel_;
    QLineEdit* searchEdit_;
    QPushButton* searchBtn_;
    QListWidget* searchResultList_;   
    QLabel* statusLabel_;
    QLineEdit* rangeLowEdit_;
    QLineEdit* rangeHighEdit_;
    QPushButton* rangeBtn_;

    ArraySequence<Person> data_;
    PersonIndexer indexer_;
    bool indexBuilt_ = false;

    void SetupUi();
    void SetupLeftPanel(QWidget* parent);
    void SetupRightPanel(QWidget* parent);
};