// SPDX-License-Identifier: GPL-3.0-or-later
#include "leveldocument.h"

#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>

#include <cstdio>

namespace
{
constexpr int HeaderSize = 19;

void writeLittleEndian32(QByteArray &bytes, int offset, quint32 value)
{
    for (int index = 0; index < 4; ++index) {
        bytes[offset + index] = static_cast<char>((value >> (index * 8)) & 0xff);
    }
}

QByteArray makeFixture(int gameVersion, int levelSize)
{
    QByteArray bytes(HeaderSize + levelSize + 4, '\0');
    bytes.replace(0, 7, QByteArrayLiteral("POP_LVL"));
    bytes[7] = static_cast<char>(gameVersion);
    bytes[8] = 1;
    bytes[9] = 5;
    writeLittleEndian32(bytes, 14, static_cast<quint32>(levelSize));

    quint32 sum = 0;
    for (int offset = HeaderSize; offset < HeaderSize + levelSize; ++offset) {
        sum += static_cast<quint8>(static_cast<unsigned char>(bytes.at(offset)));
    }
    bytes[18] = static_cast<char>(255 - (sum % 256));
    return bytes;
}

bool writeFile(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    return file.open(QIODevice::WriteOnly)
        && file.write(bytes) == bytes.size();
}

bool fail(const char *message)
{
    std::fprintf(stderr, "%s\n", message);
    return false;
}

bool testPop1EditSaveRoundTrip()
{
    QTemporaryDir directory;
    if (!directory.isValid()) {
        return fail("could not create temporary test directory");
    }

    const QString path = directory.filePath(QStringLiteral("pop1.plv"));
    QByteArray fixture = makeFixture(1, 2305);
    fixture[HeaderSize + 2250] = 37;
    quint32 sum = 0;
    for (int offset = HeaderSize; offset < HeaderSize + 2305; ++offset) {
        sum += static_cast<quint8>(static_cast<unsigned char>(fixture.at(offset)));
    }
    fixture[18] = static_cast<char>(255 - (sum % 256));
    if (!writeFile(path, fixture)) {
        return fail("could not write PoP1 test fixture");
    }

    QString error;
    auto document = LevelDocument::load(path, &error);
    if (!document || document->gameVersion() != 1
        || document->roomCount() != 24 || document->modifierCount() != 1) {
        return fail("could not load PoP1 PLV fixture");
    }
    if (!document->setForeground(0, 0, 101)
        || !document->setModifier(23, 29, 0, 201)
        || !document->isDirty()) {
        return fail("PoP1 tile edits were not recorded");
    }
    if (!document->save(path, &error) || document->isDirty()) {
        return fail("could not save edited PoP1 PLV fixture");
    }

    auto saved = LevelDocument::load(path, &error);
    if (!saved || saved->foreground(0, 0) != 101
        || saved->modifier(23, 29, 0) != 201) {
        return fail("PoP1 tile edits did not survive save and reload");
    }

    QFile savedFile(path);
    if (!savedFile.open(QIODevice::ReadOnly)) {
        return fail("could not reopen saved PoP1 fixture");
    }
    const QByteArray savedBytes = savedFile.readAll();
    if (static_cast<quint8>(static_cast<unsigned char>(
            savedBytes.at(HeaderSize + 2250))) != 37) {
        return fail("saving did not preserve an untouched PLV field");
    }
    return true;
}

bool testPop2ModifierLayout()
{
    QTemporaryDir directory;
    if (!directory.isValid()) {
        return fail("could not create temporary test directory");
    }
    const QString path = directory.filePath(QStringLiteral("pop2.plv"));
    QByteArray fixture = makeFixture(2, 12025);
    if (!writeFile(path, fixture)) {
        return fail("could not write PoP2 test fixture");
    }

    QString error;
    auto document = LevelDocument::load(path, &error);
    if (!document || document->roomCount() != 32
        || document->modifierCount() != 4) {
        return fail("could not load PoP2 PLV fixture");
    }
    if (!document->setModifier(31, 29, 3, 0xa5)
        || !document->save(path, &error)) {
        return fail("could not edit and save a PoP2 modifier");
    }
    auto saved = LevelDocument::load(path, &error);
    if (!saved || saved->modifier(31, 29, 3) != 0xa5) {
        return fail("PoP2 modifier layout did not survive save and reload");
    }
    QFile savedFile(path);
    if (!savedFile.open(QIODevice::ReadOnly)) {
        return fail("could not reopen saved PoP2 fixture");
    }
    const QByteArray savedBytes = savedFile.readAll();
    const int lastModifierOffset = HeaderSize + 960 + (31 * 30 + 29) * 4 + 3;
    if (static_cast<quint8>(static_cast<unsigned char>(
            savedBytes.at(lastModifierOffset))) != 0xa5) {
        return fail("PoP2 modifier was written to the wrong file offset");
    }
    return true;
}

bool testPop1PotionLevelSize()
{
    QTemporaryDir directory;
    if (!directory.isValid()) {
        return fail("could not create temporary test directory");
    }
    const QString path = directory.filePath(QStringLiteral("potions.plv"));
    if (!writeFile(path, makeFixture(1, 2304))) {
        return fail("could not write PoP1 potions test fixture");
    }

    QString error;
    auto document = LevelDocument::load(path, &error);
    if (!document || document->gameVersion() != 1
        || document->roomCount() != 24) {
        return fail("valid 2304-byte PoP1 level was not accepted");
    }
    return true;
}

bool testSaveThroughSymbolicLink()
{
#ifdef Q_OS_UNIX
    QTemporaryDir directory;
    if (!directory.isValid()) {
        return fail("could not create temporary test directory");
    }
    const QString target = directory.filePath(QStringLiteral("target.plv"));
    const QString link = directory.filePath(QStringLiteral("linked.plv"));
    if (!writeFile(target, makeFixture(1, 2305))
        || !QFile::link(target, link)) {
        return fail("could not create PLV symbolic-link fixture");
    }

    QString error;
    auto document = LevelDocument::load(link, &error);
    if (!document || !document->setForeground(0, 0, 42)
        || !document->save(link, &error)) {
        return fail("could not save PLV through symbolic link");
    }
    if (!QFileInfo(link).isSymLink()) {
        return fail("saving replaced the PLV symbolic link");
    }
    auto saved = LevelDocument::load(target, &error);
    if (!saved || saved->foreground(0, 0) != 42) {
        return fail("saving through link did not update the target PLV");
    }
#endif
    return true;
}

bool testInvalidFilesRejected()
{
    QTemporaryDir directory;
    if (!directory.isValid()) {
        return fail("could not create temporary test directory");
    }

    const QString path = directory.filePath(QStringLiteral("invalid.plv"));
    QByteArray fixture = makeFixture(1, 2305);
    fixture[HeaderSize] = 1;
    if (!writeFile(path, fixture)) {
        return fail("could not write checksum test fixture");
    }
    QString error;
    if (LevelDocument::load(path, &error) || error.isEmpty()) {
        return fail("PLV checksum mismatch was not rejected");
    }

    fixture = makeFixture(1, 2305);
    fixture.truncate(fixture.size() - 1);
    if (!writeFile(path, fixture) || LevelDocument::load(path, &error)) {
        return fail("truncated PLV payload was not rejected");
    }

    fixture = makeFixture(1, 2305);
    writeLittleEndian32(fixture, HeaderSize + 2305, 2001);
    if (!writeFile(path, fixture) || LevelDocument::load(path, &error)) {
        return fail("oversized PLV user data was not rejected");
    }

    fixture = makeFixture(1, 2305);
    writeLittleEndian32(fixture, 14, 2306);
    if (!writeFile(path, fixture) || LevelDocument::load(path, &error)) {
        return fail("invalid PLV level size was not rejected");
    }

    fixture = makeFixture(1, 2305);
    fixture.replace(0, 7, QByteArrayLiteral("NOT_PLV"));
    if (!writeFile(path, fixture) || LevelDocument::load(path, &error)) {
        return fail("invalid PLV signature was not rejected");
    }

    fixture = makeFixture(3, 2305);
    if (!writeFile(path, fixture) || LevelDocument::load(path, &error)) {
        return fail("unsupported PLV game version was not rejected");
    }
    return true;
}
}

int main(int argc, char *argv[])
{
    QCoreApplication application(argc, argv);

    return testPop1EditSaveRoundTrip()
        && testPop2ModifierLayout()
        && testPop1PotionLevelSize()
        && testSaveThroughSymbolicLink()
        && testInvalidFilesRejected()
        ? 0 : 1;
}
