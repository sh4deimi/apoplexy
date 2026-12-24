// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef APOPLEXY_QT_LEVELDOCUMENT_H
#define APOPLEXY_QT_LEVELDOCUMENT_H

#include <QByteArray>
#include <QString>
#include <QtGlobal>

#include <optional>

class LevelDocument final
{
public:
    static std::optional<LevelDocument> load(const QString &fileName,
                                             QString *error);

    bool save(const QString &fileName, QString *error);

    int gameVersion() const;
    int levelNumber() const;
    int roomCount() const;
    int modifierCount() const;
    QString fileName() const;
    bool isDirty() const;

    std::optional<quint8> foreground(int room, int tile) const;
    std::optional<quint8> modifier(int room, int tile, int index) const;
    bool setForeground(int room, int tile, quint8 value);
    bool setModifier(int room, int tile, int index, quint8 value);

private:
    bool validTile(int room, int tile) const;
    int foregroundOffset(int room, int tile) const;
    int modifierOffset(int room, int tile, int index) const;

    QByteArray bytes_;
    QString fileName_;
    int gameVersion_ = 0;
    int levelNumber_ = 0;
    int roomCount_ = 0;
    int modifierCount_ = 0;
    int levelSize_ = 0;
    bool dirty_ = false;
};

#endif
