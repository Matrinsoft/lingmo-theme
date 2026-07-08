#include <LingmoTheme/Metrics.h>
#include <LingmoTheme/Types.h>
#include <QtTest/QtTest>

class tst_Metrics : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void defaultSpacing();
    void namedSpacingAccessors();
    void cornerRadii();
    void shadows();
    void animations();
    void copyMove();
    void equality();
};

void tst_Metrics::defaultSpacing()
{
    Lingmo::Metrics m;
    QCOMPARE(m.spacing(0), qreal(0));
    QCOMPARE(m.spacing(1), qreal(4));
    QCOMPARE(m.spacing(4), qreal(16));
    QCOMPARE(m.spacing(10), qreal(64));
    QCOMPARE(m.spacing(99), qreal(8));
}

void tst_Metrics::namedSpacingAccessors()
{
    Lingmo::Metrics m;
    QCOMPARE(m.spacingXXSmall(), qreal(4));
    QCOMPARE(m.spacingSmall(), qreal(12));
    QCOMPARE(m.spacingMedium(), qreal(16));
    QCOMPARE(m.spacingLarge(), qreal(20));
    QCOMPARE(m.spacingXXLarge(), qreal(32));
}

void tst_Metrics::cornerRadii()
{
    Lingmo::Metrics m;
    QCOMPARE(m.cornerRadii(0).topLeft, qreal(0));
    QCOMPARE(m.cornerRadii(2).topLeft, qreal(8));
    QCOMPARE(m.cornerRadii(4).topLeft, qreal(16));
    QCOMPARE(m.cornerRadii(99).topLeft, qreal(0));

    m.setCornerRadii(3, Lingmo::CornerRadii(10));
    QCOMPARE(m.cornerRadii(3).topLeft, qreal(10));
}

void tst_Metrics::shadows()
{
    Lingmo::Metrics m;
    auto s0 = m.shadow(Lingmo::ElevationLevel::Level0);
    QCOMPARE(s0.blurRadius, qreal(0));

    auto s2 = m.shadow(Lingmo::ElevationLevel::Level2);
    QCOMPARE(s2.blurRadius, qreal(8));
    QCOMPARE(s2.offsetY, qreal(4));
    QVERIFY(s2.color.alpha() > 0);

    m.setShadow(Lingmo::ElevationLevel::Level6, Lingmo::ShadowDefinition(Qt::red, 20, 2, 2));
    auto s6 = m.shadow(Lingmo::ElevationLevel::Level6);
    QCOMPARE(s6.blurRadius, qreal(20));
}

void tst_Metrics::animations()
{
    Lingmo::Metrics m;
    auto fast = m.animation(QStringLiteral("fast"));
    QCOMPARE(fast.duration, qreal(100));

    auto normal = m.animation(QStringLiteral("normal"));
    QCOMPARE(normal.duration, qreal(200));

    auto theme = m.animation(QStringLiteral("theme"));
    QCOMPARE(theme.duration, qreal(500));

    auto missing = m.animation(QStringLiteral("nonexistent"));
    QCOMPARE(missing.duration, qreal(0));

    m.setAnimation(QStringLiteral("custom"), Lingmo::AnimationSpec(150, QStringLiteral("linear")));
    auto c = m.animation(QStringLiteral("custom"));
    QCOMPARE(c.duration, qreal(150));
    QCOMPARE(c.easing, QStringLiteral("linear"));
}

void tst_Metrics::copyMove()
{
    Lingmo::Metrics m1;
    m1.setSpacing(4, 32);

    Lingmo::Metrics m2(m1);
    QCOMPARE(m2.spacing(4), qreal(32));

    Lingmo::Metrics m3(std::move(m1));
    QCOMPARE(m3.spacing(4), qreal(32));
}

void tst_Metrics::equality()
{
    Lingmo::Metrics m1;
    Lingmo::Metrics m2;
    QCOMPARE(m1, m2);

    m1.setSpacing(1, 99);
    QVERIFY(m1 != m2);
}

QTEST_MAIN(tst_Metrics)
#include "tst_Metrics.moc"
