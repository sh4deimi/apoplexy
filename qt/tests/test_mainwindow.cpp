// SPDX-License-Identifier: GPL-3.0-or-later
#include "mainwindow.h"

#include <QApplication>
#include <QComboBox>
#include <QListWidget>

#include <cstdio>

namespace
{
bool fail(const char *message)
{
    std::fprintf(stderr, "%s\n", message);
    return false;
}
}

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    MainWindow window;

    const auto gameSelector = window.findChild<QComboBox *>();
    const auto roomList = window.findChild<QListWidget *>();
    if (gameSelector == nullptr || roomList == nullptr
        || gameSelector->count() != 2
        || gameSelector->itemText(0).contains(QStringLiteral("SNES"),
                                               Qt::CaseInsensitive)
        || gameSelector->itemText(1).contains(QStringLiteral("SNES"),
                                               Qt::CaseInsensitive)) {
        return fail("game selector must offer only PoP1 and PoP2");
    }
    if (gameSelector->currentIndex() != 0 || roomList->count() != 24) {
        return fail("PoP1 must be the initial choice with 24 rooms");
    }

    gameSelector->setCurrentIndex(1);
    if (roomList->count() != 32) {
        return fail("selecting PoP2 must show its 32-room navigator");
    }
    gameSelector->setCurrentIndex(0);
    if (roomList->count() != 24) {
        return fail("selecting PoP1 must restore its 24-room navigator");
    }
    return 0;
}
