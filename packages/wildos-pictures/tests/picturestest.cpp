#include "editor.h"
#include "imagefile.h"
#include "library.h"
#include "photogrid.h"

#include <exiv2/exiv2.hpp>

#include <QBuffer>
#include <QElapsedTimer>
#include <QImageReader>
#include <QImageWriter>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>

#include <sys/stat.h>
#include <sys/xattr.h>

// Lists pictures that need no files, for the layout.
class Made : public PhotoSource
{
public:
    using PhotoSource::setPhotos;
};

class PicturesTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir m_dir;

    // Left half red, right half blue, with a white corner at the top left.
    static QImage sample(int w = 400, int h = 300)
    {
        QImage image(w, h, QImage::Format_RGB32);
        image.fill(QColor(200, 30, 30));
        for (int y = 0; y < h; ++y) {
            for (int x = w / 2; x < w; ++x) {
                image.setPixelColor(x, y, QColor(30, 30, 200));
            }
        }
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 40; ++x) {
                image.setPixelColor(x, y, Qt::white);
            }
        }
        return image;
    }
    QString file(const QString &name) const { return m_dir.filePath(name); }
    QString jpeg(const QString &name, int orientation = 1, bool place = true)
    {
        const QString path = file(name);
        QImageWriter writer(path);
        writer.setQuality(95);
        if (!writer.write(sample())) {
            return {};
        }
        auto image = Exiv2::ImageFactory::open(path.toStdString());
        image->readMetadata();
        auto &exif = image->exifData();
        exif["Exif.Image.Orientation"] = uint16_t(orientation);
        exif["Exif.Image.Make"] = "Maker";
        exif["Exif.Image.Model"] = "Model 1";
        exif["Exif.Photo.DateTimeOriginal"] = "2024:03:09 10:11:12";
        exif["Exif.Photo.FNumber"] = Exiv2::URational(18, 10);
        exif["Exif.Photo.ExposureTime"] = Exiv2::URational(1, 640);
        exif["Exif.Photo.ISOSpeedRatings"] = uint16_t(100);
        exif["Exif.Photo.MakerNote"] = "secret preview";
        if (place) {
            exif["Exif.GPSInfo.GPSLatitudeRef"] = "N";
            exif["Exif.GPSInfo.GPSLatitude"] = "38/1 42/1 0/1";
            exif["Exif.GPSInfo.GPSLongitudeRef"] = "W";
            exif["Exif.GPSInfo.GPSLongitude"] = "9/1 8/1 0/1";
            image->xmpData()["Xmp.photoshop.City"] = "Lisbon";
            image->xmpData()["Xmp.dc.creator"] = "Someone";
            image->iptcData()["Iptc.Application2.City"] = "Lisbon";
        }
        QByteArray small;
        QBuffer buffer(&small);
        buffer.open(QIODevice::WriteOnly);
        sample(160, 120).save(&buffer, "JPG");
        Exiv2::ExifThumb thumb(exif);
        thumb.setJpegThumbnail(reinterpret_cast<const Exiv2::byte *>(small.constData()), size_t(small.size()));
        image->writeMetadata();
        return path;
    }
    static bool near(const QColor &a, const QColor &b, int by = 24)
    {
        return qAbs(a.red() - b.red()) <= by && qAbs(a.green() - b.green()) <= by && qAbs(a.blue() - b.blue()) <= by;
    }

private Q_SLOTS:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QVERIFY(m_dir.isValid());
    }

    void readsWhatACameraWrites()
    {
        const auto d = ImageFile::details(jpeg(QStringLiteral("a.jpg"), 6));
        QCOMPARE(d.size, QSize(300, 400));
        QCOMPARE(d.taken, QDateTime(QDate(2024, 3, 9), QTime(10, 11, 12)));
        QCOMPARE(d.camera, QStringLiteral("Maker Model 1"));
        QCOMPARE(d.iso, 100);
        QCOMPARE(qRound(1 / d.exposure), 640);
        QVERIFY(d.location);
        QCOMPARE(d.kind, QStringLiteral("JPEG"));
    }

    void turnsEveryWayUp()
    {
        for (int way = 1; way <= 8; ++way) {
            const QString path = jpeg(QStringLiteral("turn%1.jpg").arg(way), way);
            const QImage before = ImageFile::read(path);
            QString error;
            QVERIFY2(ImageFile::turn(path, 1, &error), qPrintable(error));
            const QImage after = ImageFile::read(path);
            const QImage wanted = before.transformed(QTransform().rotate(90));
            QCOMPARE(after.size(), wanted.size());
            for (const QPointF &at : {QPointF(0.03, 0.03), QPointF(0.97, 0.03), QPointF(0.03, 0.97), QPointF(0.97, 0.97)}) {
                const QPoint p(int(at.x() * after.width()), int(at.y() * after.height()));
                QVERIFY2(near(after.pixelColor(p), wanted.pixelColor(p)), qPrintable(QStringLiteral("way up %1").arg(way)));
            }
        }
    }

    void removesTheLocationAndNothingElse()
    {
        const QString path = jpeg(QStringLiteral("place.jpg"));
        QString error;
        QVERIFY2(ImageFile::removeLocation(path, &error), qPrintable(error));
        const auto d = ImageFile::details(path);
        QVERIFY(!d.location);
        QCOMPARE(d.camera, QStringLiteral("Maker Model 1"));
        QVERIFY(d.taken.isValid());
        QFile raw(path);
        QVERIFY(raw.open(QIODevice::ReadOnly));
        const QByteArray bytes = raw.readAll();
        QVERIFY(!bytes.contains("Lisbon"));
        QVERIFY(bytes.contains("Someone"));
    }

    void removesTheLocationFromOtherKinds_data()
    {
        QTest::addColumn<QString>("name");
        for (const char *kind : {"webp", "png", "tif", "avif", "heic", "jxl"}) {
            if (QImageWriter::supportedImageFormats().contains(kind)) {
                QTest::newRow(kind) << QStringLiteral("where.") + QLatin1String(kind);
            }
        }
    }
    void removesTheLocationFromOtherKinds()
    {
        QFETCH(QString, name);
        const QString from = jpeg(QStringLiteral("from.jpg"));
        QString error;
        const QByteArray contents = ImageFile::encode(sample(), name, from, &error);
        QVERIFY2(!contents.isEmpty(), qPrintable(error));
        const QString path = file(name);
        QVERIFY(ImageFile::create(path, contents, &error));
        if (!ImageFile::details(path).location) {
            QSKIP("This kind has nowhere to put it");
        }
        QVERIFY2(ImageFile::removeLocation(path, &error), qPrintable(error));
        QVERIFY(!ImageFile::details(path).location);
        QVERIFY(!ImageFile::read(path).isNull());
        QFile::remove(path);
    }

    void keepsPermissionsMarksAndLinks()
    {
        const QString path = jpeg(QStringLiteral("kept.jpg"));
        QFile::setPermissions(path, QFile::ReadOwner | QFile::WriteOwner);
        const bool marks = ImageFile::setFavourite(path, true);
        const QString link = file(QStringLiteral("link.jpg"));
        QVERIFY(QFile::link(path, link));
        QString error;
        QVERIFY(ImageFile::turn(link, 1, &error));
        QVERIFY(QFileInfo(link).isSymLink());
        QCOMPARE(ImageFile::details(path).size, QSize(300, 400));
        struct stat info;
        QCOMPARE(::stat(QFile::encodeName(path).constData(), &info), 0);
        QCOMPARE(int(info.st_mode & 0777), 0600);
        if (marks) {
            QVERIFY(ImageFile::isFavourite(path));
        }
    }

    // A folder nothing can be written in, and a drive with no room left,
    // both leave the picture exactly as it was.
    void aFailedSaveLeavesTheOriginal()
    {
        const QString path = jpeg(QStringLiteral("whole.jpg"));
        QFile file(path);
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QByteArray before = file.readAll();
        file.close();
        QString error;
        QVERIFY(!ImageFile::replace(path, QByteArray(), &error));
        if (::geteuid() != 0) {
            const QString folder = m_dir.filePath(QStringLiteral("shut"));
            QVERIFY(QDir().mkpath(folder));
            const QString inside = folder + QStringLiteral("/in.jpg");
            QVERIFY(QFile::copy(path, inside));
            QFile::setPermissions(folder, QFile::ReadOwner | QFile::ExeOwner);
            QVERIFY(!ImageFile::replace(inside, "something else", &error));
            QVERIFY(!error.isEmpty());
            QFile::setPermissions(folder, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
            QFile shut(inside);
            QVERIFY(shut.open(QIODevice::ReadOnly));
            QCOMPARE(shut.readAll(), before);
        }
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), before);
    }

    void hiddenPixelsAreGone()
    {
        const QString path = jpeg(QStringLiteral("private.jpg"));
        Edit edit;
        Mark hide;
        hide.kind = Mark::Hide;
        // Over the white corner, in the picture's own pixels.
        hide.points = {{-1, -1}, {60, -1}, {60, 60}, {-1, 60}};
        edit.marks = {hide};
        const QImage full = ImageFile::read(path);
        for (const qreal angle : {0.0, 7.5}) {
            edit.angle = angle;
            const QImage out = Develop::run(full, full.size(), edit);
            int white = 0;
            for (int y = 0; y < out.height(); ++y) {
                for (int x = 0; x < out.width(); ++x) {
                    white += qGreen(out.pixel(x, y)) > 60 ? 1 : 0;
                }
            }
            QCOMPARE(white, 0);
        }
        edit.angle = 0;
        QString error;
        const QByteArray contents = ImageFile::encode(Develop::run(full, full.size(), edit), path, path, &error);
        QVERIFY(!contents.isEmpty());
        // Nor in a small preview, or in the camera's own notes.
        auto image = Exiv2::ImageFactory::open(reinterpret_cast<const Exiv2::byte *>(contents.constData()), size_t(contents.size()));
        image->readMetadata();
        QVERIFY(Exiv2::ExifThumbC(image->exifData()).copy().empty());
        QVERIFY(Exiv2::PreviewManager(*image).getPreviewProperties().empty());
        QVERIFY(!contents.contains("secret preview"));
        QVERIFY(contents.contains("Maker"));
        QCOMPARE(int(image->exifData()["Exif.Image.Orientation"].toInt64()), 1);
    }

    void marksStayOnWhatTheyWereDrawnOn()
    {
        const QImage full = sample();
        Edit edit;
        Mark hide;
        hide.kind = Mark::Hide;
        hide.points = {{0, 0}, {40, 0}, {40, 40}, {0, 40}};
        edit.marks = {hide};
        edit.quarters = 1;
        edit.flipped = true;
        edit.angle = -4;
        const QImage out = Develop::run(full, full.size(), edit);
        for (int y = 0; y < out.height(); ++y) {
            for (int x = 0; x < out.width(); ++x) {
                QVERIFY(qGreen(out.pixel(x, y)) < 100);
            }
        }
    }

    void straighteningLeavesNoEmptyCorners()
    {
        QImage full(400, 300, QImage::Format_RGB32);
        full.fill(Qt::white);
        for (const qreal angle : {-15.0, -3.5, 0.5, 15.0}) {
            Edit edit;
            edit.angle = angle;
            const QImage out = Develop::run(full, full.size(), edit);
            QVERIFY(qAbs(double(out.width()) / out.height() - 4.0 / 3) < 0.02);
            for (const QPoint &at : {QPoint(1, 1), QPoint(out.width() - 2, 1), QPoint(1, out.height() - 2), QPoint(out.width() - 2, out.height() - 2)}) {
                QVERIFY(out.pixelColor(at).green() > 240);
            }
        }
    }

    void previewAndSavedFileMatch()
    {
        const QImage full = sample(1600, 1200);
        Edit edit;
        edit.quarters = 1;
        edit.crop = QRectF(0.1, 0.2, 0.6, 0.5);
        edit.brightness = 20;
        edit.warmth = 30;
        const QImage big = Develop::run(full, full.size(), edit);
        const QImage small = Develop::run(full.scaledToWidth(400, Qt::SmoothTransformation), full.size(), edit);
        QVERIFY(qAbs(big.width() / 4 - small.width()) <= 1);
        for (const QPointF &at : {QPointF(0.2, 0.2), QPointF(0.8, 0.8), QPointF(0.2, 0.9)}) {
            QVERIFY(near(big.pixelColor(int(at.x() * big.width()), int(at.y() * big.height())), small.pixelColor(int(at.x() * small.width()), int(at.y() * small.height())), 6));
        }
    }

    void redEyeOnlyTouchesRed()
    {
        QImage face(200, 200, QImage::Format_RGB32);
        face.fill(QColor(220, 180, 160));
        for (int y = 90; y < 110; ++y) {
            for (int x = 90; x < 110; ++x) {
                face.setPixelColor(x, y, QColor(210, 40, 45));
            }
        }
        Edit edit;
        Mark eye;
        eye.kind = Mark::RedEye;
        eye.points = {{100, 100}};
        eye.size = 30;
        edit.marks = {eye};
        const QImage out = Develop::run(face, face.size(), edit);
        QVERIFY(out.pixelColor(100, 100).red() < 70);
        QVERIFY(near(out.pixelColor(100, 80), QColor(220, 180, 160), 10));
    }

    void editorSavesACopyAndUndoes()
    {
        const QString path = jpeg(QStringLiteral("edit.jpg"));
        PictureEditor editor;
        QSignalSpy opened(&editor, &PictureEditor::opened);
        QSignalSpy saved(&editor, &PictureEditor::saved);
        editor.open(path);
        QTRY_VERIFY(editor.ready());
        QVERIFY(editor.canSave());
        QVERIFY(!editor.modified());
        editor.rotate();
        editor.flip();
        editor.cropTo(1);
        QCOMPARE(editor.outputSize().width(), editor.outputSize().height());
        editor.undo();
        editor.undo();
        QCOMPARE(editor.outputSize(), QSize(300, 400));
        editor.startMark(QStringLiteral("box"), Qt::red, {0.2, 0.2});
        editor.dragMark({0.2, 0.2});
        editor.endMark();
        editor.undo();
        QVERIFY(!editor.modified());
        editor.rotate();
        editor.saveCopy();
        QTRY_COMPARE(saved.count(), 1);
        const QString copy = saved.first().first().toString();
        QVERIFY(copy != path);
        QCOMPARE(ImageFile::details(copy).size, QSize(300, 400));
        QCOMPARE(ImageFile::details(path).size, QSize(400, 300));
        QVERIFY(ImageFile::details(copy).taken.isValid());
        editor.save();
        QTRY_COMPARE(saved.count(), 2);
        QCOMPARE(ImageFile::details(path).size, QSize(300, 400));
    }

    void rowsFillTheWidth()
    {
        QList<Photo> photos;
        for (int i = 0; i < 20000; ++i) {
            Photo p;
            p.path = QStringLiteral("/p/%1.jpg").arg(i);
            p.width = i % 3 ? 1300 : 867;
            p.height = i % 3 ? 867 : 1300;
            p.taken = QDateTime(QDate(2026, 12, 1), QTime(12, 0)).toMSecsSinceEpoch() - qint64(i) * 3600'000;
            photos.append(p);
        }
        Made source;
        PhotoGrid grid;
        grid.setSource(&source);
        grid.setWidth(960);
        QElapsedTimer timer;
        timer.start();
        source.setPhotos(photos);
        // Every step of the size slider lays all of them out again.
        QVERIFY2(timer.elapsed() < 200, qPrintable(QString::number(timer.elapsed())));
        QVERIFY(grid.headingCount() > 20);
        for (int i = 0; i < photos.size(); ++i) {
            const QRectF tile = grid.tile(i);
            QVERIFY(tile.right() <= 960.5);
            QVERIFY(tile.height() <= 178.01);
        }
        const int middle = grid.firstAt(grid.height() / 2);
        QVERIFY(grid.tile(middle).bottom() >= grid.height() / 2);
        QVERIFY(grid.tile(middle - 1).bottom() < grid.height() / 2 + 180);
        QVERIFY(grid.tile(grid.beside(middle, 1)).top() > grid.tile(middle).top());
        QCOMPARE(grid.lastAt(grid.height() + 1), 19999);
    }

    void selectingARange()
    {
        QList<Photo> photos;
        for (int i = 0; i < 10; ++i) {
            Photo p;
            p.path = QString::number(i);
            photos.append(p);
        }
        Made source;
        source.setPhotos(photos);
        source.toggle(2);
        source.selectTo(5);
        QCOMPARE(source.selectedCount(), 4);
        photos.removeAt(3);
        source.setPhotos(photos);
        QCOMPARE(source.selectedCount(), 3);
        source.clearSelection();
        QCOMPARE(source.selectedCount(), 0);
    }
};

QTEST_MAIN(PicturesTest)
#include "picturestest.moc"
