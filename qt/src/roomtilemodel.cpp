// SPDX-License-Identifier: GPL-3.0-or-later
#include "roomtilemodel.h"

#include "leveldocument.h"

RoomTileModel::RoomTileModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void RoomTileModel::setDocument(LevelDocument *document, int room)
{
    beginResetModel();
    document_ = document;
    room_ = room;
    endResetModel();
}

int RoomTileModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() || document_ == nullptr ? 0 : 30;
}

int RoomTileModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid() || document_ == nullptr) {
        return 0;
    }
    return 2 + document_->modifierCount();
}

QVariant RoomTileModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || document_ == nullptr
        || index.row() < 0 || index.row() >= 30
        || index.column() < 0 || index.column() >= columnCount()) {
        return {};
    }

    if (index.column() == 0) {
        return role == Qt::DisplayRole ? QVariant(index.row() + 1) : QVariant{};
    }
    if (role != Qt::DisplayRole && role != Qt::EditRole) {
        return {};
    }

    if (index.column() == 1) {
        const auto value = document_->foreground(room_, index.row());
        return value ? QVariant(*value) : QVariant{};
    }

    const auto value = document_->modifier(room_, index.row(), index.column() - 2);
    return value ? QVariant(*value) : QVariant{};
}

QVariant RoomTileModel::headerData(int section, Qt::Orientation orientation,
                                   int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    if (section == 0) {
        return tr("Tile");
    }
    if (section == 1) {
        return tr("Foreground");
    }
    if (document_ != nullptr && section >= 2
        && section < 2 + document_->modifierCount()) {
        return tr("Modifier %1").arg(section - 1);
    }
    return {};
}

Qt::ItemFlags RoomTileModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    Qt::ItemFlags itemFlags = QAbstractTableModel::flags(index);
    if (document_ != nullptr && index.column() > 0) {
        itemFlags |= Qt::ItemIsEditable;
    }
    return itemFlags;
}

bool RoomTileModel::setData(const QModelIndex &index, const QVariant &value,
                            int role)
{
    if (role != Qt::EditRole || document_ == nullptr || !index.isValid()
        || index.row() < 0 || index.row() >= 30
        || index.column() <= 0 || index.column() >= columnCount()) {
        return false;
    }

    bool valid = false;
    const int byteValue = value.toInt(&valid);
    if (!valid || byteValue < 0 || byteValue > 255) {
        return false;
    }

    const bool changed = index.column() == 1
        ? document_->setForeground(room_, index.row(),
                                   static_cast<quint8>(byteValue))
        : document_->setModifier(room_, index.row(), index.column() - 2,
                                 static_cast<quint8>(byteValue));
    if (!changed) {
        return false;
    }
    emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
    emit documentModified();
    return true;
}
