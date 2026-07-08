#include <LingmoTheme/ThemeValidator.h>
#include <LingmoTheme/Theme.h>
#include <QtTest/QtTest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QFile>

class tst_Validator : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void validLightTheme();
    void validDarkTheme();
    void invalidEmpty();
    void invalidColor();
    void invalidColorScheme();
    void missingPalette();
    void invalidRange();
    void invalidOpacity();
};

void tst_Validator::validLightTheme()
{
    QFile f(QStringLiteral(DATA_DIR "/themes/default/light.json"));
    QVERIFY(f.open(QIODevice::ReadOnly));
    QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    QVERIFY(doc.isObject());

    auto result = Lingmo::validateThemeJson(doc.object());
    QVERIFY(result.valid) << qPrintable(result.errors.join(QStringLiteral("; ")));
}

void tst_Validator::validDarkTheme()
{
    QFile f(QStringLiteral(DATA_DIR "/themes/default/dark.json"));
    QVERIFY(f.open(QIODevice::ReadOnly));
    QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    QVERIFY(doc.isObject());

    auto result = Lingmo::validateThemeJson(doc.object());
    QVERIFY(result.valid) << qPrintable(result.errors.join(QStringLiteral("; ")));
}

void tst_Validator::invalidEmpty()
{
    auto result = Lingmo::validateThemeJson(QJsonObject());
    QVERIFY(!result.valid);
    QCOMPARE(result.errors.size(), 1);
}

void tst_Validator::invalidColor()
{
    QJsonObject obj;
    obj[QStringLiteral("palette")] = QJsonObject{
        {QStringLiteral("background"), QStringLiteral("not-a-color")}
    };

    auto result = Lingmo::validateThemeJson(obj);
    QVERIFY(!result.valid);
    bool found = false;
    for (const auto &e : result.errors) {
        if (e.contains(QStringLiteral("background"))) { found = true; break; }
    }
    QVERIFY(found);
}

void tst_Validator::invalidColorScheme()
{
    QJsonObject obj;
    obj[QStringLiteral("colorScheme")] = QStringLiteral("neon");
    obj[QStringLiteral("palette")] = QJsonObject{
        {QStringLiteral("background"), QStringLiteral("#ffffff")}
    };

    auto result = Lingmo::validateThemeJson(obj);
    QVERIFY(!result.valid);
}

void tst_Validator::missingPalette()
{
    QJsonObject obj;
    auto result = Lingmo::validateThemeJson(obj);
    QVERIFY(!result.valid);
    QVERIFY(result.errors.first().contains(QStringLiteral("palette")));
}

void tst_Validator::invalidRange()
{
    QJsonObject palette;
    palette[QStringLiteral("background")] = QStringLiteral("#ffffff");
    palette[QStringLiteral("foreground")] = QStringLiteral("#000000");

    QJsonObject typography;
    typography[QStringLiteral("body")] = QJsonObject{
        {QStringLiteral("pointSize"), 9999},
        {QStringLiteral("weight"), 9999}
    };

    QJsonObject obj;
    obj[QStringLiteral("palette")] = palette;
    obj[QStringLiteral("typography")] = typography;

    auto result = Lingmo::validateThemeJson(obj);
    QVERIFY(!result.valid);
    QVERIFY(result.errors.size() >= 1);
}

void tst_Validator::invalidOpacity()
{
    QJsonObject palette;
    palette[QStringLiteral("background")] = QStringLiteral("#ffffff");

    QJsonObject obj;
    obj[QStringLiteral("palette")] = palette;
    obj[QStringLiteral("opacity")] = QJsonObject{
        {QStringLiteral("disabled"), 99}
    };

    auto result = Lingmo::validateThemeJson(obj);
    QVERIFY(!result.valid);
    QVERIFY(result.errors.first().contains(QStringLiteral("opacity")));
}

QTEST_MAIN(tst_Validator)
#include "tst_Validator.moc"
