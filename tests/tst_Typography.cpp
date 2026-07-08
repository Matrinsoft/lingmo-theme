#include <LingmoTheme/Typography.h>
#include <LingmoTheme/Types.h>
#include <QtTest/QtTest>

class tst_Typography : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void defaultConstruction();
    void copyMove();
    void fontByRole();
    void allFonts();
    void equality();
};

void tst_Typography::defaultConstruction()
{
    Lingmo::Typography t;
    auto body = t.font(Lingmo::FontRole::Body);
    QCOMPARE(body.family, QStringLiteral("Noto Sans CJK SC"));
    QCOMPARE(body.pointSize, qreal(14));
    QCOMPARE(body.weight, QFont::Normal);
    QCOMPARE(body.lineHeight, qreal(1.5));

    auto heading = t.font(Lingmo::FontRole::Heading);
    QCOMPARE(heading.weight, QFont::Bold);
    QCOMPARE(heading.pointSize, qreal(20));
}

void tst_Typography::copyMove()
{
    Lingmo::Typography t1;
    t1.setFont(Lingmo::FontRole::Body, {QStringLiteral("Arial"), 12, QFont::Normal, 1.3});

    Lingmo::Typography t2(t1);
    QCOMPARE(t2.font(Lingmo::FontRole::Body).family, QStringLiteral("Arial"));

    Lingmo::Typography t3;
    t3 = t1;
    QCOMPARE(t3.font(Lingmo::FontRole::Body).family, QStringLiteral("Arial"));

    Lingmo::Typography t4(std::move(t1));
    QCOMPARE(t4.font(Lingmo::FontRole::Body).family, QStringLiteral("Arial"));
}

void tst_Typography::fontByRole()
{
    Lingmo::Typography t;
    auto cap = t.font(Lingmo::FontRole::Caption);
    QCOMPARE(cap.pointSize, qreal(12));

    auto mono = t.font(Lingmo::FontRole::Monospace);
    QCOMPARE(mono.family, QStringLiteral("JetBrains Mono"));
}

void tst_Typography::allFonts()
{
    Lingmo::Typography t;
    auto all = t.allFonts();
    QCOMPARE(all.size(), 6);

    Lingmo::FontDefinition fd{QStringLiteral("Custom"), 18, QFont::DemiBold, 1.2};
    t.setFont(Lingmo::FontRole::Body, fd);
    QCOMPARE(t.font(Lingmo::FontRole::Body).family, QStringLiteral("Custom"));
}

void tst_Typography::equality()
{
    Lingmo::Typography t1;
    Lingmo::Typography t2;
    QCOMPARE(t1, t2);

    t1.setFont(Lingmo::FontRole::Body, {QStringLiteral("Different"), 10, QFont::Normal, 1.0});
    QVERIFY(t1 != t2);
}

QTEST_MAIN(tst_Typography)
#include "tst_Typography.moc"
