// cut FILE START END DURATION X Y W H [CANCEL_MS]: one copy, as the app saves
// it, with what came of it on standard output. tests/run.sh checks the copies.
#include "cutter.h"

#include <QCoreApplication>
#include <QTimer>

#include <cstdio>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    const QStringList a = app.arguments();
    if (a.size() < 9) {
        return 2;
    }
    Cutter *cutter = Cutter::instance();
    QObject::connect(cutter, &Cutter::saved, &app, [](const QString &path) {
        std::printf("SAVED %s\n", qPrintable(path));
        QCoreApplication::exit(0);
    }, Qt::QueuedConnection);
    QObject::connect(cutter, &Cutter::failed, &app, [](const QString &message) {
        std::printf("FAILED %s\n", qPrintable(message));
        QCoreApplication::exit(1);
    }, Qt::QueuedConnection);
    cutter->save(a[1], a[2].toDouble(), a[3].toDouble(), a[4].toDouble(), QRectF(a[5].toDouble(), a[6].toDouble(), a[7].toDouble(), a[8].toDouble()));
    if (a.size() > 9) {
        QTimer::singleShot(a[9].toInt(), &app, [cutter] {
            std::printf("CANCELLED at %.2f\n", cutter->progress());
            cutter->cancel();
            QCoreApplication::exit(3);
        });
    }
    return app.exec();
}
