// SPDX-License-Identifier: GPL-3.0-or-later
#include "roomtileview.h"

#include "leveldocument.h"

#include <QColor>
#include <QCoreApplication>
#include <QDir>
#include <QFont>
#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QPalette>
#include <QPen>
#include <QRectF>
#include <QStringList>

namespace
{
constexpr int TileCount = 30;
constexpr int ColumnCount = 10;
constexpr qreal Margin = 24.0;
constexpr qreal Gap = 8.0;
constexpr qreal HeaderHeight = 76.0;
constexpr qreal BottomMargin = 24.0;

QString findAssetRoot()
{
    const QStringList startDirectories{
        QDir::currentPath(), QCoreApplication::applicationDirPath()};
    for (const QString &startDirectory : startDirectories) {
        QDir directory(startDirectory);
        for (int depth = 0; depth < 6; ++depth) {
            if (directory.exists(QStringLiteral("png/mini_pop1"))
                && directory.exists(QStringLiteral("png/mini_misc/unknown.png"))) {
                return directory.absolutePath();
            }
            if (!directory.cdUp()) {
                break;
            }
        }
    }
    return {};
}

QString miniTileName(int foreground, int modifier)
{
    return QStringLiteral("%1_%2.png")
        .arg(foreground, 2, 16, QLatin1Char('0'))
        .arg(modifier, 2, 16, QLatin1Char('0'));
}
}

RoomTileView::RoomTileView(QWidget *parent)
    : QWidget(parent),
      assetRoot_(findAssetRoot())
{
    setMinimumSize(480, 360);
    setMouseTracking(true);
    if (!assetRoot_.isEmpty()) {
        unknownTileImage_.load(
            QDir(assetRoot_).filePath(QStringLiteral("png/mini_misc/unknown.png")));
    }
}

void RoomTileView::setDocument(LevelDocument *document, int room)
{
    document_ = document;
    if (document_ != nullptr) {
        gameVersion_ = document_->gameVersion();
    }
    room_ = room;
    selectedTile_ = 0;
    update();
}

void RoomTileView::setGameVersion(int gameVersion)
{
    if (gameVersion < 1 || gameVersion > 2 || gameVersion == gameVersion_) {
        return;
    }
    gameVersion_ = gameVersion;
    update();
}

int RoomTileView::selectedTile() const
{
    return selectedTile_;
}

void RoomTileView::setSelectedTile(int tile)
{
    if (tile < 0 || tile >= TileCount || tile == selectedTile_) {
        return;
    }
    selectedTile_ = tile;
    update();
}

QRectF RoomTileView::tileRect(int tile) const
{
    const qreal availableWidth = width() - 2.0 * Margin;
    const qreal availableHeight = height() - HeaderHeight - BottomMargin;
    const qreal cellWidth =
        (availableWidth - (ColumnCount - 1) * Gap) / ColumnCount;
    const qreal cellHeight = (availableHeight - 2.0 * Gap) / 3.0;
    const int column = tile % ColumnCount;
    const int row = tile / ColumnCount;
    return QRectF(Margin + column * (cellWidth + Gap),
                  HeaderHeight + row * (cellHeight + Gap),
                  cellWidth, cellHeight);
}

QImage RoomTileView::pop1TileImage(int foreground, int modifier)
{
    int tile = foreground;
    if (tile > 31 && tile != 43) {
        tile %= 32;
    }
    switch (tile) {
    case 6:
    case 15:
        modifier = 0;
        break;
    case 19:
    case 30:
        if (modifier > 0 && modifier < 64) {
            modifier = 1;
        }
        break;
    case 23:
        if (modifier > 0) {
            modifier = 1;
        }
        break;
    }

    const QString name = miniTileName(tile, modifier);
    if (!imageCache_.contains(name)) {
        QImage image;
        if (!assetRoot_.isEmpty()) {
            image.load(QDir(assetRoot_).filePath(
                QStringLiteral("png/mini_pop1/") + name));
        }
        imageCache_.insert(name, image);
    }
    return imageCache_.value(name);
}

void RoomTileView::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), palette().color(QPalette::Window));

    painter.setPen(palette().color(QPalette::WindowText));
    QFont titleFont = font();
    titleFont.setPointSize(titleFont.pointSize() + 2);
    titleFont.setWeight(QFont::DemiBold);
    painter.setFont(titleFont);
    painter.drawText(QRectF(Margin, 14.0, width() - 2.0 * Margin, 30.0),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     document_ == nullptr
                         ? tr("ROOM PREVIEW")
                         : tr("ROOM %1").arg(room_ + 1));

    painter.setPen(palette().color(QPalette::Mid));
    QFont hintFont = font();
    hintFont.setPointSize(qMax(8, hintFont.pointSize() - 1));
    painter.setFont(hintFont);
    QString hint = gameVersion_ == 1
        ? (assetRoot_.isEmpty()
               ? tr("Sample PoP1 tile IDs — open a level to preview its rooms.")
               : tr("PoP1 sample tiles — open a level to preview its rooms."))
        : tr("PoP2 tile-ID sample — open a level to preview its rooms.");
    if (document_ != nullptr) {
        if (document_->gameVersion() == 1) {
            hint = assetRoot_.isEmpty()
                ? tr("PoP1 artwork assets were not found; showing tile IDs.")
                : tr("PoP1 pixel-art preview — select a tile to edit its bytes.");
        } else {
            hint = tr("PoP2 tile IDs — game artwork rendering is not migrated yet.");
        }
    }
    painter.drawText(QRectF(Margin, 44.0, width() - 2.0 * Margin, 20.0),
                     Qt::AlignLeft | Qt::AlignVCenter, hint);

    for (int tile = 0; tile < TileCount; ++tile) {
        const QRectF card = tileRect(tile);
        const bool selected = tile == selectedTile_;
        const QColor base = palette().color(QPalette::Base);
        painter.setPen(QPen(selected ? palette().color(QPalette::Highlight)
                                     : palette().color(QPalette::Mid),
                            selected ? 2.0 : 1.0));
        painter.setBrush(base);
        painter.drawRoundedRect(card, 5.0, 5.0);

        const int foreground = document_ != nullptr
            ? document_->foreground(room_, tile).value_or(0)
            : tile;
        const int modifier = document_ != nullptr
            ? document_->modifier(room_, tile, 0).value_or(0)
            : 0;
        const QRectF artwork = card.adjusted(5.0, 5.0, -5.0, -22.0);

        if (gameVersion_ == 1) {
            QImage image = pop1TileImage(foreground, modifier);
            if (image.isNull()) {
                image = unknownTileImage_;
            }
            if (!image.isNull()) {
                const qreal scale = qMin(
                    artwork.width() / image.width(),
                    artwork.height() / image.height());
                const QSizeF imageSize(image.width() * scale,
                                       image.height() * scale);
                const QRectF destination(
                    artwork.center().x() - imageSize.width() / 2.0,
                    artwork.center().y() - imageSize.height() / 2.0,
                    imageSize.width(), imageSize.height());
                painter.drawImage(destination, image);
            } else {
                painter.fillRect(artwork, base.darker(115));
                painter.setPen(palette().color(QPalette::WindowText));
                painter.drawText(artwork, Qt::AlignCenter,
                                 tr("%1").arg(foreground, 2, 16,
                                              QLatin1Char('0')).toUpper());
            }
        } else {
            const QColor tileColor =
                QColor::fromHsv((foreground * 47 + 205) % 360, 125, 175);
            painter.fillRect(artwork, tileColor);
            painter.setPen(Qt::white);
            painter.drawText(artwork, Qt::AlignCenter,
                             tr("%1").arg(foreground, 2, 16,
                                          QLatin1Char('0')).toUpper());
        }

        painter.setPen(palette().color(QPalette::WindowText));
        QFont labelFont = font();
        labelFont.setPointSize(qMax(7, labelFont.pointSize() - 2));
        painter.setFont(labelFont);
        painter.drawText(QRectF(card.left(), card.bottom() - 19.0,
                                card.width(), 16.0),
                         Qt::AlignCenter, tr("%1").arg(tile + 1, 2, 10,
                                                       QLatin1Char('0')));
    }
}

void RoomTileView::mousePressEvent(QMouseEvent *event)
{
    if (document_ != nullptr && event->button() == Qt::LeftButton) {
        for (int tile = 0; tile < TileCount; ++tile) {
            if (tileRect(tile).contains(event->position())) {
                if (tile != selectedTile_) {
                    selectedTile_ = tile;
                    update();
                    emit selectedTileChanged(tile);
                }
                return;
            }
        }
    }
    QWidget::mousePressEvent(event);
}
