#include "PersonTableModel.hpp"

PersonTableModel::PersonTableModel(QObject* parent) : QAbstractTableModel(parent) {}

void PersonTableModel::SetData(const ArraySequence<Person>& data) {
    beginResetModel();
    data_ = data;
    endResetModel();
}

int PersonTableModel::rowCount(const QModelIndex&) const {
    return data_.GetCount();
}

int PersonTableModel::columnCount(const QModelIndex&) const {
    return 4;   
}

QVariant PersonTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) return {};

    int row = index.row();
    int col = index.column();
    if (row < 0 || row >= data_.GetCount()) return {};

    const Person& p = data_.Get(row);
    switch (col) {
        case 0: return QString::fromStdString(p.GetFirstName());
        case 1: return QString::fromStdString(p.GetMiddleName());
        case 2: return QString::fromStdString(p.GetLastName());
        case 3: return p.GetBirthYear();
    }
    return {};
}

QVariant PersonTableModel::headerData(int section, Qt::Orientation orientation,
                                       int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) return {};
    switch (section) {
        case 0: return "Имя";
        case 1: return "Отчество";
        case 2: return "Фамилия";
        case 3: return "Год рождения";
    }
    return {};
}