// SPDX-License-Identifier: GPL-3.0-or-later
#include "leveldocument.h"
#include "roomtileview.h"

#include <QApplication>
#include <QFile>
#include <QImage>
#include <QMouseEvent>
#include <QPainter>
#include <QTemporaryDir>

#include <cstdio>

namespace
{
constexpr int HeaderSize = 19;
constexpr int LevelSize = 2305;

void writeLittleEndian32(QByteArray &bytes, int offset, quint32 value)
{
    for (int index = 0; index < 4; ++index) {
        bytes[offset + index] = static_cast<char>((value >> (index * 8)) & 0xff);
    }
}

QByteArray makePop1Fixture()
{
    QByteArray bytes(HeaderSize + LevelSize + 4, '\0');
    bytes.replace(0, 7, QByteArrayLiteral("POP_LVL"));
    bytes[7] = 1;
    bytes[8] = 1;
    writeLittleEndian32(bytes, 14, LevelSize);

    // The renderer should reduce the PoP1 variant 33 to the matching tile 1.
    bytes[HeaderSize] = 33;
    quint32 sum = 0;
    for (int offset = HeaderSize; offset < HeaderSize + LevelSize; ++offset) {
        sum += static_cast<quint8>(static_cast<unsigned char>(bytes.at(offset)));
    }
    bytes[18] = static_cast<char>(255 - (sum % 256));
    return bytes;
}

bool fail(const char *message)
{
    std::fprintf(stderr, "%s\n", message);
    return false;
}

bool firstTileMatches(const QImage &rendered, const QImage &expected)
{
    const QImage scaledExpected = expected.scaled(
        30, 60, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    for (int y = 0; y < scaledExpected.height(); ++y) {
        for (int x = 0; x < scaledExpected.width(); ++x) {
            if (rendered.pixelColor(29 + x, 86 + y)
                != scaledExpected.pixelColor(x, y)) {
                return false;
            }
        }
    }
    return true;
}

bool testPop1PreviewAndSelection()
{
    QTemporaryDir directory;
    if (!directory.isValid()) {
        return fail("could not create temporary test directory");
    }
    const QString path = directory.filePath(QStringLiteral("preview.plv"));
    QFile levelFile(path);
    if (!levelFile.open(QIODevice::WriteOnly)) {
        return fail("could not create preview PLV fixture");
    }
    const QByteArray fixture = makePop1Fixture();
    if (levelFile.write(fixture) != fixture.size()) {
        return fail("could not write preview PLV fixture");
    }
    levelFile.close();

    QString error;
    auto document = LevelDocument::load(path, &error);
    if (!document) {
        return fail("could not load preview PLV fixture");
    }

    const QImage expected(QStringLiteral("png/mini_pop1/01_00.png"));
    if (expected.isNull()) {
        return fail("bundled PoP1 preview tile is unavailable");
    }
    const QImage sampleTile(QStringLiteral("png/mini_pop1/00_00.png"));
    if (sampleTile.isNull()) {
        return fail("bundled PoP1 sample tile is unavailable");
    }

    RoomTileView view;
    view.resize(520, 407);
    view.show();
    QApplication::processEvents();

    QImage rendered(view.size(), QImage::Format_ARGB32);
    rendered.fill(Qt::transparent);
    QPainter painter(&rendered);
    view.render(&painter);
    painter.end();
    if (!firstTileMatches(rendered, sampleTile)) {
        return fail("PoP1 sample room was not shown before opening a level");
    }

    view.setDocument(&*document, 0);
    QApplication::processEvents();
    rendered.fill(Qt::transparent);
    QPainter levelPainter(&rendered);
    view.render(&levelPainter);
    levelPainter.end();

    if (!firstTileMatches(rendered, expected)) {
        return fail("PoP1 room preview did not render the expected tile art");
    }

    const QPointF clickPosition(92.0, 100.0);
    QMouseEvent click(QEvent::MouseButtonPress, clickPosition, clickPosition,
                      Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
    QApplication::sendEvent(&view, &click);
    if (view.selectedTile() != 1) {
        return fail("clicking a room tile did not change the selection");
    }
    return true;
}
}

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    return testPop1PreviewAndSelection() ? 0 : 1;
}
