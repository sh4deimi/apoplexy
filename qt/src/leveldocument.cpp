// SPDX-License-Identifier: GPL-3.0-or-later
#include "leveldocument.h"

#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

#include <utility>

namespace
{
constexpr int HeaderSize = 19;
constexpr int ForegroundBytesPerRoom = 30;
constexpr int MaxUserDataSize = 2000;
constexpr qint64 MaxFileSize = HeaderSize + 12025 + 4 + MaxUserDataSize;

quint8 byteAt(const QByteArray &bytes, int offset)
{
    return static_cast<quint8>(static_cast<unsigned char>(bytes.at(offset)));
}

quint32 readLittleEndian32(const QByteArray &bytes, int offset)
{
    return static_cast<quint32>(byteAt(bytes, offset))
        | (static_cast<quint32>(byteAt(bytes, offset + 1)) << 8)
        | (static_cast<quint32>(byteAt(bytes, offset + 2)) << 16)
        | (static_cast<quint32>(byteAt(bytes, offset + 3)) << 24);
}

quint8 calculateChecksum(const QByteArray &bytes, int levelSize)
{
    quint32 sum = 0;
    for (int offset = HeaderSize; offset < HeaderSize + levelSize; ++offset) {
        sum += byteAt(bytes, offset);
    }
    return static_cast<quint8>(255 - (sum % 256));
}
}

std::optional<LevelDocument> LevelDocument::load(const QString &fileName,
                                                 QString *error)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return std::nullopt;
    }
    if (file.size() > MaxFileSize) {
        if (error != nullptr) {
            *error = QStringLiteral("The PLV file exceeds the supported size.");
        }
        return std::nullopt;
    }

    QByteArray bytes = file.readAll();
    if (file.error() != QFileDevice::NoError) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return std::nullopt;
    }
    if (bytes.size() < HeaderSize) {
        if (error != nullptr) {
            *error = QStringLiteral("The file is too short to contain a PLV header.");
        }
        return std::nullopt;
    }
    if (bytes.first(7) != QByteArrayLiteral("POP_LVL")) {
        if (error != nullptr) {
            *error = QStringLiteral("The file does not have a POP_LVL signature.");
        }
        return std::nullopt;
    }

    const int gameVersion = byteAt(bytes, 7);
    if (gameVersion != 1 && gameVersion != 2) {
        if (error != nullptr) {
            *error = QStringLiteral("Only PoP1 and PoP2 PLV files are supported.");
        }
        return std::nullopt;
    }

    const quint32 levelSizeValue = readLittleEndian32(bytes, 14);
    const bool validLevelSize = gameVersion == 1
        ? (levelSizeValue == 2304 || levelSizeValue == 2305)
        : levelSizeValue == 12025;
    if (!validLevelSize) {
        if (error != nullptr) {
            *error = QStringLiteral("The PLV file declares an invalid level size.");
        }
        return std::nullopt;
    }

    const int levelSize = static_cast<int>(levelSizeValue);
    const int userDataCountOffset = HeaderSize + levelSize;
    if (bytes.size() < userDataCountOffset + 4) {
        if (error != nullptr) {
            *error = QStringLiteral("The PLV payload is truncated.");
        }
        return std::nullopt;
    }
    const quint32 userDataSize = readLittleEndian32(bytes, userDataCountOffset);
    if (userDataSize > MaxUserDataSize
        || userDataSize > static_cast<quint32>(
            bytes.size() - userDataCountOffset - 4)) {
        if (error != nullptr) {
            *error = QStringLiteral("The PLV user data is oversized or truncated.");
        }
        return std::nullopt;
    }

    if (byteAt(bytes, 18) != calculateChecksum(bytes, levelSize)) {
        if (error != nullptr) {
            *error = QStringLiteral("The PLV checksum is invalid.");
        }
        return std::nullopt;
    }

    LevelDocument document;
    document.bytes_ = std::move(bytes);
    document.fileName_ = fileName;
    document.gameVersion_ = gameVersion;
    document.levelNumber_ = gameVersion == 1 ? byteAt(document.bytes_, 9) : 0;
    document.roomCount_ = gameVersion == 1 ? 24 : 32;
    document.modifierCount_ = gameVersion == 1 ? 1 : 4;
    document.levelSize_ = levelSize;
    return document;
}

bool LevelDocument::save(const QString &fileName, QString *error)
{
    QByteArray updatedBytes = bytes_;
    updatedBytes[18] = static_cast<char>(calculateChecksum(updatedBytes, levelSize_));

    QString targetFileName = fileName;
    const QFileInfo targetInfo(fileName);
    if (targetInfo.isSymLink()) {
        targetFileName = targetInfo.canonicalFilePath();
        if (targetFileName.isEmpty()) {
            if (error != nullptr) {
                *error = QStringLiteral("Could not resolve the PLV symbolic link.");
            }
            return false;
        }
    }

    QSaveFile file(targetFileName);
    if (!file.open(QIODevice::WriteOnly)) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return false;
    }
    if (file.write(updatedBytes) != updatedBytes.size()) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        file.cancelWriting();
        return false;
    }
    if (!file.commit()) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return false;
    }

    bytes_ = std::move(updatedBytes);
    fileName_ = fileName;
    dirty_ = false;
    return true;
}

int LevelDocument::gameVersion() const
{
    return gameVersion_;
}

int LevelDocument::levelNumber() const
{
    return levelNumber_;
}

int LevelDocument::roomCount() const
{
    return roomCount_;
}

int LevelDocument::modifierCount() const
{
    return modifierCount_;
}

QString LevelDocument::fileName() const
{
    return fileName_;
}

bool LevelDocument::isDirty() const
{
    return dirty_;
}

std::optional<quint8> LevelDocument::foreground(int room, int tile) const
{
    if (!validTile(room, tile)) {
        return std::nullopt;
    }
    return byteAt(bytes_, foregroundOffset(room, tile));
}

std::optional<quint8> LevelDocument::modifier(int room, int tile, int index) const
{
    if (!validTile(room, tile) || index < 0 || index >= modifierCount_) {
        return std::nullopt;
    }
    return byteAt(bytes_, modifierOffset(room, tile, index));
}

bool LevelDocument::setForeground(int room, int tile, quint8 value)
{
    if (!validTile(room, tile)) {
        return false;
    }
    const int offset = foregroundOffset(room, tile);
    if (byteAt(bytes_, offset) != value) {
        bytes_[offset] = static_cast<char>(value);
        dirty_ = true;
    }
    return true;
}

bool LevelDocument::setModifier(int room, int tile, int index, quint8 value)
{
    if (!validTile(room, tile) || index < 0 || index >= modifierCount_) {
        return false;
    }
    const int offset = modifierOffset(room, tile, index);
    if (byteAt(bytes_, offset) != value) {
        bytes_[offset] = static_cast<char>(value);
        dirty_ = true;
    }
    return true;
}

bool LevelDocument::validTile(int room, int tile) const
{
    return room >= 0 && room < roomCount_ && tile >= 0 && tile < 30;
}

int LevelDocument::foregroundOffset(int room, int tile) const
{
    return HeaderSize + room * ForegroundBytesPerRoom + tile;
}

int LevelDocument::modifierOffset(int room, int tile, int index) const
{
    const int foregroundSize = roomCount_ * ForegroundBytesPerRoom;
    const int bytesPerTile = modifierCount_;
    return HeaderSize + foregroundSize
        + (room * ForegroundBytesPerRoom + tile) * bytesPerTile + index;
}

