// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef APOPLEXY_QT_ROOMTILEVIEW_H
#define APOPLEXY_QT_ROOMTILEVIEW_H

#include <QHash>
#include <QImage>
#include <QWidget>

class LevelDocument;
class QMouseEvent;
class QPaintEvent;
class QRectF;

class RoomTileView final : public QWidget
{
    Q_OBJECT

public:
    explicit RoomTileView(QWidget *parent = nullptr);

    void setGameVersion(int gameVersion);
    void setDocument(LevelDocument *document, int room);
    int selectedTile() const;
    void setSelectedTile(int tile);

signals:
    void selectedTileChanged(int tile);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QRectF tileRect(int tile) const;
    QImage pop1TileImage(int foreground, int modifier);

    LevelDocument *document_ = nullptr;
    QString assetRoot_;
    QHash<QString, QImage> imageCache_;
    QImage unknownTileImage_;
    int gameVersion_ = 1;
    int room_ = 0;
    int selectedTile_ = 0;
};

#endif
