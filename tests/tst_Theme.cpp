#include <LingmoTheme/Theme.h>
#include <LingmoTheme/ColorPalette.h>
#include <LingmoTheme/Typography.h>
#include <LingmoTheme/Metrics.h>
#include <LingmoTheme/Types.h>
#include <QtTest/QtTest>

class tst_Theme : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void singletonInstance();
    void defaultValues();
    void accentColor();
    void colorScheme();
    void setPalette();
    void setTypography();
    void setMetrics();
    void loadFromFile();
    void shadowAndAnimation();
    void cornerRadii();
};

void tst_Theme::singletonInstance()
{
    auto *t1 = Lingmo::Theme::instance();
    auto *t2 = Lingmo::Theme::instance();
    QVERIFY(t1 != nullptr);
    QCOMPARE(t1, t2);
}

void tst_Theme::defaultValues()
{
    auto *t = Lingmo::Theme::instance();
    QCOMPARE(t->accentColor(), QColor(26, 115, 232));
    QCOMPARE(t->colorScheme(), Lingmo::ColorScheme::Light);
    QCOMPARE(t->themeName(), QStringLiteral("default"));

    auto p = t->palette();
    QCOMPARE(p.background(), QColor(255, 255, 255));
    QCOMPARE(p.foreground(), QColor(0, 0, 0));

    auto typ = t->typography();
    QCOMPARE(typ.font(Lingmo::FontRole::Body).family, QStringLiteral("Noto Sans CJK SC"));
    QCOMPARE(typ.font(Lingmo::FontRole::Heading).weight, QFont::Bold);
}

void tst_Theme::accentColor()
{
    auto *t = Lingmo::Theme::instance();
    QSignalSpy spy(t, &Lingmo::Theme::accentColorChanged);
    QSignalSpy themeSpy(t, &Lingmo::Theme::themeChanged);

    t->setAccentColor(Qt::red);
    QCOMPARE(t->accentColor(), Qt::red);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(themeSpy.count(), 1);
}

void tst_Theme::colorScheme()
{
    auto *t = Lingmo::Theme::instance();
    QSignalSpy spy(t, &Lingmo::Theme::colorSchemeChanged);

    t->setColorScheme(Lingmo::ColorScheme::Dark);
    QCOMPARE(t->colorScheme(), Lingmo::ColorScheme::Dark);
    QCOMPARE(spy.count(), 1);

    t->setColorScheme(Lingmo::ColorScheme::Light);
    QCOMPARE(spy.count(), 2);
}

void tst_Theme::setPalette()
{
    auto *t = Lingmo::Theme::instance();
    Lingmo::ColorPalette p;
    p.setBackground(QColor(30, 30, 30));
    p.setForeground(QColor(200, 200, 200));
    p.setAccent(QColor(100, 150, 255));

    QSignalSpy spy(t, &Lingmo::Theme::paletteChanged);
    t->setPalette(p);

    auto p2 = t->palette();
    QCOMPARE(p2.background(), QColor(30, 30, 30));
    QCOMPARE(p2.foreground(), QColor(200, 200, 200));
    QCOMPARE(spy.count(), 1);
}

void tst_Theme::setTypography()
{
    auto *t = Lingmo::Theme::instance();
    Lingmo::Typography typ;
    Lingmo::FontDefinition fd;
    fd.family = QStringLiteral("Roboto");
    fd.pointSize = 16;
    fd.weight = QFont::Medium;
    typ.setFont(Lingmo::FontRole::Body, fd);

    QSignalSpy spy(t, &Lingmo::Theme::typographyChanged);
    t->setTypography(typ);

    QCOMPARE(t->typography().font(Lingmo::FontRole::Body).family, QStringLiteral("Roboto"));
    QCOMPARE(spy.count(), 1);
}

void tst_Theme::setMetrics()
{
    auto *t = Lingmo::Theme::instance();
    Lingmo::Metrics m;
    m.setSpacing(4, 24);

    QSignalSpy spy(t, &Lingmo::Theme::metricsChanged);
    t->setMetrics(m);
    QCOMPARE(t->metrics().spacing(4), qreal(24));
    QCOMPARE(spy.count(), 1);
}

void tst_Theme::loadFromFile()
{
    QTemporaryDir tmpDir;
    QVERIFY(tmpDir.isValid());

    QString themePath = tmpDir.path() + QStringLiteral("/theme.json");
    QFile f(themePath);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write(R"({
        "accentColor": "#ff6600",
        "colorScheme": "dark",
        "themeName": "test",
        "palette": {
            "background": "#1a1a2e",
            "foreground": "#e0e0e0",
            "accent": "#ff6600"
        }
    })");
    f.close();

    Lingmo::Theme t;
    QVERIFY(t.loadFromFile(themePath));
    QCOMPARE(t.accentColor(), QColor(0xFF, 0x66, 0x00));
    QCOMPARE(t.colorScheme(), Lingmo::ColorScheme::Dark);
    QCOMPARE(t.themeName(), QStringLiteral("test"));
    QCOMPARE(t.palette().background(), QColor(0x1A, 0x1A, 0x2E));
    QCOMPARE(t.palette().foreground(), QColor(0xE0, 0xE0, 0xE0));

    QVERIFY(!t.loadFromFile(QStringLiteral("/nonexistent/theme.json")));
}

void tst_Theme::shadowAndAnimation()
{
    auto *t = Lingmo::Theme::instance();
    auto s = t->shadow(Lingmo::ElevationLevel::Level2);
    QCOMPARE(s.blurRadius, qreal(8));

    auto a = t->animation(QStringLiteral("normal"));
    QCOMPARE(a.duration, qreal(200));
}

void tst_Theme::cornerRadii()
{
    auto *t = Lingmo::Theme::instance();
    auto r = t->cornerRadii(2);
    QCOMPARE(r.topLeft, qreal(8));
}

QTEST_MAIN(tst_Theme)
#include "tst_Theme.moc"
