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

    void enter()
    {
        const QString code = QStringLiteral("482913");
        const QString bank = QStringLiteral("Confirm your payment - Brave");
        QVERIFY(Box::takesEnter(Box::Words, false, code, code, bank));
        // A box for each character.
        QVERIFY(Box::takesEnter(Box::Figures, false, QStringLiteral("3"), code, bank));
        // The page emptied the box or went on to another.
        QVERIFY(!Box::takesEnter(Box::Figures, false, {}, code, bank));
        QVERIFY(!Box::takesEnter(Box::Words, false, QStringLiteral("Dear 482913"), code, bank));
        QVERIFY(!Box::takesEnter(Box::Words, true, code, code, bank));
        QVERIFY(!Box::takesEnter(Box::Other, false, code, code, bank));
        QVERIFY(!Box::takesEnter(Box::Words, false, code, code, QStringLiteral("(2) WhatsApp - Brave")));
        QVERIFY(!Box::takesEnter(Box::Words, false, code, code, QStringLiteral("Support chat - Brave")));
        QVERIFY(Box::takesEnter(Box::Words, false, QStringLiteral("3"), code, QStringLiteral("Log in | Discord - Brave")));
        QVERIFY(Box::takesEnter(Box::Words, false, code, code, QStringLiteral("Verify your email - Brave")));
    }
};

QTEST_GUILESS_MAIN(CodeFillTest)
#include "codefilltest.moc"
