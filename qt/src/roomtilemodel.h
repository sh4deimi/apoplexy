// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef APOPLEXY_QT_ROOMTILEMODEL_H
#define APOPLEXY_QT_ROOMTILEMODEL_H

#include <QAbstractTableModel>

class LevelDocument;

class RoomTileModel final : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit RoomTileModel(QObject *parent = nullptr);

    void setDocument(LevelDocument *document, int room);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index,
                  int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

signals:
    void documentModified();

private:
    LevelDocument *document_ = nullptr;
    int room_ = 0;
};

#endif
