/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "box.h"

#include <QTest>

using namespace WildOS;

class CodeFillTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void codes()
    {
        QVERIFY(Box::isCode(QStringLiteral("482913")));
        QVERIFY(Box::isCode(QStringLiteral("G4K7")));
        QVERIFY(!Box::isCode(QStringLiteral("123")));
        QVERIFY(!Box::isCode(QStringLiteral("rm -rf ~")));
        QVERIFY(!Box::isCode(QStringLiteral("482913\n")));
        QVERIFY(!Box::isCode(QString()));
    }

    void boxes()
    {
        const QString browser = QStringLiteral("brave-browser");
        QVERIFY(Box::takesCode(Box::Words, {}, browser, 0));
        QVERIFY(Box::takesCode(Box::Figures, {}, browser, 50000));
        QVERIFY(Box::takesCode(Box::Words, {}, browser, 5000));
        // The address bar, one with something in it, or a box clicked much later.
        QVERIFY(!Box::takesCode(Box::Other, {}, browser, 5000));
        QVERIFY(!Box::takesCode(Box::Figures, QStringLiteral("4"), browser, 0));
        QVERIFY(!Box::takesCode(Box::Words, {}, browser, 30000));
        QVERIFY(!Box::takesCode(Box::Words, {}, QStringLiteral("org.wildos.files"), 5000));
        QVERIFY(!Box::takesCode(Box::Terminal, {}, browser, 0));
        QVERIFY(!Box::takesCode(Box::Words, {}, QStringLiteral("org.wildos.messages"), 0));
        QVERIFY(!Box::takesCode(Box::Figures, {}, QStringLiteral("Signal"), 0));
    }
};

QTEST_GUILESS_MAIN(CodeFillTest)
#include "codefilltest.moc"
