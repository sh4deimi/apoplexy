// SPDX-License-Identifier: GPL-3.0-or-later
#include "mainwindow.h"

#include "leveldocument.h"
#include "roomtileview.h"
#include "roomtilemodel.h"

#include <QAction>
#include <QAbstractItemView>
#include <QCloseEvent>
#include <QComboBox>
#include <QDockWidget>
#include <QFileDialog>
#include <QFileInfo>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QKeySequence>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSpinBox>
#include <QStatusBar>
#include <QSignalBlocker>
#include <QStyledItemDelegate>
#include <QTableView>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>

#include <utility>

namespace
{
int roomCountForGameVersion(int gameVersion)
{
    return gameVersion == 1 ? 24 : 32;
}

class ByteSpinBoxDelegate final : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &,
                          const QModelIndex &) const override
    {
        auto *editor = new QSpinBox(parent);
        editor->setRange(0, 255);
        return editor;
    }

    void setEditorData(QWidget *editor, const QModelIndex &index) const override
    {
        auto *spinBox = qobject_cast<QSpinBox *>(editor);
        if (spinBox != nullptr) {
            spinBox->setValue(index.data(Qt::EditRole).toInt());
        }
    }

    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override
    {
        auto *spinBox = qobject_cast<QSpinBox *>(editor);
        if (spinBox != nullptr) {
            model->setData(index, spinBox->value(), Qt::EditRole);
        }
    }

    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                              const QModelIndex &) const override
    {
        editor->setGeometry(option.rect);
    }
};
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Apoplexy Qt"));
    resize(1120, 720);
    setMinimumSize(760, 500);

    roomTileView_ = new RoomTileView(this);
    setCentralWidget(roomTileView_);
    createMenus();
    createRoomNavigator();
    createRoomProperties();

    connect(tileModel_, &RoomTileModel::documentModified,
            this, &MainWindow::updateWindowTitle);
    connect(tileModel_, &QAbstractItemModel::dataChanged,
            roomTileView_, [this] { roomTileView_->update(); });
    connect(roomTileView_, &RoomTileView::selectedTileChanged,
            this, [this](int tile) {
                const QModelIndex index = tileModel_->index(tile, 1);
                tileTable_->setCurrentIndex(index);
                tileTable_->scrollTo(index);
            });
    connect(tileTable_->selectionModel(),
            &QItemSelectionModel::currentChanged,
            this, [this](const QModelIndex &current, const QModelIndex &) {
                if (current.isValid()) {
                    roomTileView_->setSelectedTile(current.row());
                }
            });
    selectRoom(selectedRoom_);
    updateWindowTitle();
    statusBar()->showMessage(
        tr("PoP1 selected. Open a PoP1 PLV level to begin."));
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    QAction *openAction = fileMenu->addAction(tr("&Open level..."));
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openLevel);

    saveAction_ = fileMenu->addAction(tr("&Save"));
    saveAction_->setShortcut(QKeySequence::Save);
    saveAction_->setEnabled(false);
    connect(saveAction_, &QAction::triggered, this, &MainWindow::saveLevel);

    saveAsAction_ = fileMenu->addAction(tr("Save &As..."));
    saveAsAction_->setEnabled(false);
    connect(saveAsAction_, &QAction::triggered, this, &MainWindow::saveLevelAs);
    fileMenu->addSeparator();

    QAction *exitAction = fileMenu->addAction(tr("E&xit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    viewMenu_ = menuBar()->addMenu(tr("&View"));
    QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
    QAction *aboutAction = helpMenu->addAction(tr("&About Apoplexy Qt"));
    connect(aboutAction, &QAction::triggered, this, [this] {
        QMessageBox::about(
            this, tr("About Apoplexy Qt"),
            tr("Apoplexy Qt can open, edit, and save PoP1 and PoP2 PLV "
               "levels. PoP1 rooms include bundled pixel-art tile previews; "
               "additional formats and PoP2 artwork are still being "
               "migrated."));
    });

    auto *toolbar = addToolBar(tr("Room navigation"));
    toolbar->setMovable(false);
    toolbar->addWidget(new QLabel(tr("Game:"), toolbar));
    gameSelector_ = new QComboBox(toolbar);
    gameSelector_->addItems({tr("Prince of Persia 1"),
                             tr("Prince of Persia 2")});
    gameSelector_->setCurrentIndex(selectedGameVersion_ - 1);
    connect(gameSelector_, &QComboBox::currentIndexChanged, this,
            [this](int index) {
                if (index >= 0) {
                    selectGameVersion(index + 1);
                }
            });
    toolbar->addWidget(gameSelector_);
    toolbar->addSeparator();

    QAction *previousAction = toolbar->addAction(tr("Previous room"));
    previousAction->setShortcut(QKeySequence(Qt::Key_PageUp));
    connect(previousAction, &QAction::triggered, this, [this] {
        const int roomCount = level_
            ? level_->roomCount()
            : roomCountForGameVersion(selectedGameVersion_);
        selectRoom((selectedRoom_ + roomCount - 2) % roomCount + 1);
    });

    QAction *nextAction = toolbar->addAction(tr("Next room"));
    nextAction->setShortcut(QKeySequence(Qt::Key_PageDown));
    connect(nextAction, &QAction::triggered, this, [this] {
        const int roomCount = level_
            ? level_->roomCount()
            : roomCountForGameVersion(selectedGameVersion_);
        selectRoom(selectedRoom_ % roomCount + 1);
    });

    viewMenu_->addAction(toolbar->toggleViewAction());
}

void MainWindow::createRoomNavigator()
{
    auto *dock = new QDockWidget(tr("Room navigator"), this);
    dock->setObjectName(QStringLiteral("roomNavigatorDock"));
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);

    roomList_ = new QListWidget(dock);
    for (int room = 1; room <= roomCountForGameVersion(selectedGameVersion_);
         ++room) {
        roomList_->addItem(tr("Room %1").arg(room));
    }
    connect(roomList_, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row >= 0) {
            selectRoom(row + 1);
        }
    });

    dock->setWidget(roomList_);
    addDockWidget(Qt::LeftDockWidgetArea, dock);
    viewMenu_->addAction(dock->toggleViewAction());
}

void MainWindow::selectGameVersion(int gameVersion)
{
    if (gameVersion < 1 || gameVersion > 2
        || gameVersion == selectedGameVersion_) {
        return;
    }
    if (!maybeSave()) {
        const QSignalBlocker blocker(gameSelector_);
        gameSelector_->setCurrentIndex(selectedGameVersion_ - 1);
        return;
    }

    selectedGameVersion_ = gameVersion;
    level_.reset();
    roomTileView_->setGameVersion(gameVersion);
    saveAction_->setEnabled(false);
    saveAsAction_->setEnabled(false);
    roomList_->clear();
    for (int room = 1; room <= roomCountForGameVersion(selectedGameVersion_);
         ++room) {
        roomList_->addItem(tr("Room %1").arg(room));
    }
    selectedRoom_ = 1;
    selectRoom(selectedRoom_);
    updateWindowTitle();
    statusBar()->showMessage(
        gameVersion == 1
            ? tr("PoP1 selected. Open a PoP1 PLV level to begin.")
            : tr("PoP2 selected. Open a PoP2 PLV level to begin."));
}

void MainWindow::createRoomProperties()
{
    auto *dock = new QDockWidget(tr("Room properties"), this);
    dock->setObjectName(QStringLiteral("roomPropertiesDock"));
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);

    auto *panel = new QWidget(dock);
    auto *layout = new QVBoxLayout(panel);
    roomNumberLabel_ = new QLabel(panel);
    roomNumberLabel_->setStyleSheet(
        QStringLiteral("font-size: 18px; font-weight: 600;"));
    auto *dataStatus = new QLabel(
        tr("Double-click a byte value to edit it (0–255)."),
        panel);
    tileModel_ = new RoomTileModel(this);
    tileTable_ = new QTableView(panel);
    tileTable_->setModel(tileModel_);
    tileTable_->setItemDelegate(new ByteSpinBoxDelegate(tileTable_));
    tileTable_->setSelectionBehavior(QAbstractItemView::SelectItems);
    tileTable_->setEditTriggers(QAbstractItemView::DoubleClicked
                                | QAbstractItemView::EditKeyPressed);
    tileTable_->horizontalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents);
    tileTable_->verticalHeader()->setDefaultSectionSize(24);
    layout->addWidget(roomNumberLabel_);
    layout->addWidget(dataStatus);
    layout->addWidget(tileTable_);

    dock->setWidget(panel);
    addDockWidget(Qt::RightDockWidgetArea, dock);
    viewMenu_->addAction(dock->toggleViewAction());
}

void MainWindow::openLevel()
{
    const QString selectedFile = QFileDialog::getOpenFileName(
        this, tr("Open level"), QString(),
        selectedGameVersion_ == 1
            ? tr("PoP1 PLV levels (*.plv);;All files (*)")
            : tr("PoP2 PLV levels (*.plv);;All files (*)"));
    if (selectedFile.isEmpty()) {
        return;
    }

    QString error;
    std::optional<LevelDocument> loaded = LevelDocument::load(selectedFile, &error);
    if (!loaded) {
        QMessageBox::critical(this, tr("Could not open level"), error);
        return;
    }
    if (loaded->gameVersion() != selectedGameVersion_) {
        QMessageBox::critical(
            this, tr("Wrong level type"),
            selectedGameVersion_ == 1
                ? tr("This is a PoP2 level. Select Prince of Persia 2 before "
                     "opening it.")
                : tr("This is a PoP1 level. Select Prince of Persia 1 before "
                     "opening it."));
        return;
    }
    if (!maybeSave()) {
        return;
    }

    level_ = std::move(loaded);

    roomList_->clear();
    for (int room = 1; room <= level_->roomCount(); ++room) {
        roomList_->addItem(tr("Room %1").arg(room));
    }

    saveAction_->setEnabled(true);
    saveAsAction_->setEnabled(true);
    selectRoom(1);
    updateWindowTitle();
    const QString loadedMessage = level_->gameVersion() == 1
        ? tr("Loaded PoP1 level %1 — %2 rooms")
              .arg(level_->levelNumber())
              .arg(level_->roomCount())
        : tr("Loaded PoP2 PLV — %1 rooms").arg(level_->roomCount());
    statusBar()->showMessage(loadedMessage);
}

void MainWindow::saveLevel()
{
    if (level_) {
        saveLevelTo(level_->fileName());
    }
}

void MainWindow::saveLevelAs()
{
    if (!level_) {
        return;
    }
    const QString selectedFile = QFileDialog::getSaveFileName(
        this, tr("Save level as"), level_->fileName(),
        tr("Apoplexy levels (*.plv);;All files (*)"));
    if (!selectedFile.isEmpty()) {
        saveLevelTo(selectedFile);
    }
}

bool MainWindow::saveLevelTo(const QString &fileName)
{
    if (!level_) {
        return false;
    }
    QString error;
    if (!level_->save(fileName, &error)) {
        QMessageBox::critical(this, tr("Could not save level"), error);
        return false;
    }
    updateWindowTitle();
    statusBar()->showMessage(tr("Saved %1").arg(QFileInfo(fileName).fileName()));
    return true;
}

bool MainWindow::maybeSave()
{
    if (!level_ || !level_->isDirty()) {
        return true;
    }

    const QMessageBox::StandardButton answer = QMessageBox::warning(
        this, tr("Unsaved changes"),
        tr("Save changes to %1 before continuing?")
            .arg(QFileInfo(level_->fileName()).fileName()),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
        QMessageBox::Save);
    if (answer == QMessageBox::Save) {
        saveLevel();
        return level_ && !level_->isDirty();
    }
    return answer == QMessageBox::Discard;
}

void MainWindow::updateWindowTitle()
{
    const QString name = level_
        ? QFileInfo(level_->fileName()).fileName()
        : tr("Untitled");
    setWindowTitle(tr("%1[*] — Apoplexy Qt").arg(name));
    setWindowModified(level_ && level_->isDirty());
}

void MainWindow::selectRoom(int roomNumber)
{
    const int roomCount = level_
        ? level_->roomCount()
        : roomCountForGameVersion(selectedGameVersion_);
    if (roomNumber < 1 || roomNumber > roomCount) {
        return;
    }

    selectedRoom_ = roomNumber;
    roomList_->setCurrentRow(roomNumber - 1);
    roomNumberLabel_->setText(tr("Room %1").arg(roomNumber));
    tileModel_->setDocument(level_ ? &*level_ : nullptr, roomNumber - 1);
    roomTileView_->setDocument(level_ ? &*level_ : nullptr, roomNumber - 1);
    if (level_) {
        tileTable_->setCurrentIndex(tileModel_->index(0, 1));
    }
    statusBar()->showMessage(tr("Selected room %1").arg(roomNumber));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}
