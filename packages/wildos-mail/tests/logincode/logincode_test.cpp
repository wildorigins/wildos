#include "logincode.h"

#include <QTest>

class LoginCodeTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void find_data()
    {
        QTest::addColumn<QString>("text");
        QTest::addColumn<QString>("code");
        const auto row = [](const char *name, const char *text, const char *code) {
            QTest::newRow(name) << QString::fromUtf8(text) << QString::fromUtf8(code);
        };
        row("subject", "Your verification code is 482913", "482913");
        row("number first", "482913 is your one-time code", "482913");
        row("no space", "Your code:482913", "482913");
        row("letter in front", "G-482913 is your Google verification code", "482913");
        row("two halves", "Your sign-in code\n\n482 913\n\nIt lasts ten minutes.", "482913");
        row("four digits", "Your PIN is 7731.", "7731");
        row("own line below", "Enter this code to finish signing in:\n\n  90417362\n\nDidn't ask for it? Call 0800 123 4567.", "90417362");
        row("footer", "Use code 482913 to sign in.\n\nExample Ltd, 1600 High Street, London. Company 08123456", "482913");
        row("german", "Ihr Bestätigungscode lautet 482913", "482913");
        row("french", "Votre code de vérification : 482913", "482913");
        row("spanish", "Tu código es 4829", "4829");
        row("polish", "Twój kod to 482913", "482913");
        row("russian", "Ваш код подтверждения: 482913", "482913");
        row("greek", "Ο κωδικός σας είναι 482913", "482913");
        row("chinese", "您的验证码是482913，5分钟内有效", "482913");
        row("japanese", "認証コード：482913", "482913");
        row("korean", "인증번호 [482913]", "482913");
        row("arabic", "رمز التحقق الخاص بك هو 482913", "482913");

        row("order", "Your order 48291377 has shipped", "");
        row("order code", "Order code: 48291377. Thank you for shopping with us.", "");
        row("voucher", "Use discount code 20202 for 20% off", "");
        row("voucher in letters", "Use code SUMMER2026 by 31 August", "");
        row("postcode", "Zip code 94107", "");
        row("price", "Your code is on its way. You paid £1250.00", "");
        row("year", "The dress code for our 2026 party", "");
        row("link", "Enter your code at https://example.com/482913", "");
        row("far away", "The code is in the app on your phone. Open it, choose your account and follow the steps there. Case 48291377", "");
        row("phone", "No code? Call +44 20 7946 0958", "");
        row("reference", "Ticket ABC-482913, about the code review", "");
        row("no number", "Your one-time code is on its way", "");
    }
    void find()
    {
        QFETCH(QString, text);
        QFETCH(QString, code);
        QCOMPARE(LoginCode::find(text), code);
    }
    void about()
    {
        QVERIFY(LoginCode::isAbout(QStringLiteral("Your sign-in code")));
        QVERIFY(!LoginCode::isAbout(QStringLiteral("Lunch on Tuesday?")));
        QVERIFY(!LoginCode::isAbout(QStringLiteral("Your voucher code inside")));
    }
};

QTEST_MAIN(LoginCodeTest)
#include "logincode_test.moc"
