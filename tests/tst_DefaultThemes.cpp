#include <LingmoTheme/Theme.h>
#include <LingmoTheme/ColorPalette.h>
#include <QtTest/QtTest>
#include <QFile>

class tst_DefaultThemes : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void loadLightTheme();
    void loadDarkTheme();
    void loadInvalidTheme();
};

void tst_DefaultThemes::loadLightTheme()
{
    Lingmo::Theme theme;
    QString dir = QStringLiteral(DATA_DIR "/themes/default");
    QVERIFY(theme.loadFromDir(dir));
    QCOMPARE(theme.colorScheme(), Lingmo::ColorScheme::Light);
    QVERIFY(theme.palette().background().isValid());
    QVERIFY(theme.palette().foreground().isValid());
    QCOMPARE(theme.palette().background(), QColor(0xFF, 0xFF, 0xFF));
}

void tst_DefaultThemes::loadDarkTheme()
{
    Lingmo::Theme theme;
    QString path = QStringLiteral(DATA_DIR "/themes/default/dark.json");
    QVERIFY(theme.loadFromFile(path));
    QCOMPARE(theme.colorScheme(), Lingmo::ColorScheme::Dark);
    QCOMPARE(theme.palette().background(), QColor(0x1A, 0x1A, 0x2E));
}

void tst_DefaultThemes::loadInvalidTheme()
{
    QTemporaryDir tmp;
    QVERIFY(tmp.isValid());
    QString path = tmp.path() + QStringLiteral("/bad.json");
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write("{invalid json}");
    f.close();

    Lingmo::Theme theme;
    QVERIFY(!theme.loadFromFile(path));
}

QTEST_MAIN(tst_DefaultThemes)
#include "tst_DefaultThemes.moc"
