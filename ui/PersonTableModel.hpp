#pragma once

#include <QAbstractTableModel>
#include "Person.hpp"
#include "ArraySequence.hpp"

class PersonTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit PersonTableModel(QObject* parent = nullptr);

    void SetData(const ArraySequence<Person>& data);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

private:
    ArraySequence<Person> data_;
};