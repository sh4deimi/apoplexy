// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef APOPLEXY_QT_MAINWINDOW_H
#define APOPLEXY_QT_MAINWINDOW_H

#include "leveldocument.h"

#include <QMainWindow>

#include <optional>

class QAction;
class QCloseEvent;
class QComboBox;
class QLabel;
class QListWidget;
class QMenu;
class QTableView;
class RoomTileView;
class RoomTileModel;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void createMenus();
    void createRoomNavigator();
    void createRoomProperties();
    void selectGameVersion(int gameVersion);
    void openLevel();
    void saveLevel();
    void saveLevelAs();
    bool saveLevelTo(const QString &fileName);
    bool maybeSave();
    void updateWindowTitle();
    void selectRoom(int roomNumber);

    RoomTileView *roomTileView_ = nullptr;
    QComboBox *gameSelector_ = nullptr;
    QListWidget *roomList_ = nullptr;
    QLabel *roomNumberLabel_ = nullptr;
    QMenu *viewMenu_ = nullptr;
    QTableView *tileTable_ = nullptr;
    RoomTileModel *tileModel_ = nullptr;
    QAction *saveAction_ = nullptr;
    QAction *saveAsAction_ = nullptr;
    std::optional<LevelDocument> level_;
    int selectedGameVersion_ = 1;
    int selectedRoom_ = 1;
};

#endif
