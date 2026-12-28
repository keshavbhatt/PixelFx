// Pictures loaded by Qt with the KDE runtime's picture plugins on the path, as in the snap. Those
// plugins bring libraries that libvips is also built on, in other versions.

#include <QCoreApplication>
#include <QImage>
#include <QImageReader>
#include <QTest>

#include <pfx/image.h>
#include <pfx/io.h>

using namespace Qt::StringLiterals;

namespace {
const QString kKdePlugins = u"/snap/kf6-core24/current/usr/lib/x86_64-linux-gnu/plugins"_s;
}

class TestImagePlugins : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        if (!QFile::exists(kKdePlugins + u"/imageformats/kimg_raw.so"_s)) {
            QSKIP("The KDE runtime is not on this computer");
        }
        QCoreApplication::addLibraryPath(kKdePlugins);
        QVERIFY(QImageReader::supportedImageFormats().contains("cr2")); // kimg_raw is there
        QVERIFY(!pfx::writableExtensions().empty());                    // libvips is loaded
    }

    void aPictureOfUnknownFormatLoads_data()
    {
        QTest::addColumn<QByteArray>("format");
        for (const char* format : {"png", "jpg", "webp", "tif"}) {
            QTest::newRow(format) << QByteArray(format);
        }
    }

    void aPictureOfUnknownFormatLoads()
    {
        QFETCH(QByteArray, format);
        const pfx::Image picture(96, 64);
        const auto encoded = pfx::encode(picture, "." + format.toStdString());
        QVERIFY(encoded.ok());
        const QByteArray data(reinterpret_cast<const char*>(encoded.value().data()),
                              static_cast<qsizetype>(encoded.value().size()));
        for (int i = 0; i < 20; ++i) {
            QCOMPARE(QImage::fromData(data).size(), QSize(96, 64));
        }
    }
};

QTEST_GUILESS_MAIN(TestImagePlugins)
#include "tst_image_plugins.moc"
