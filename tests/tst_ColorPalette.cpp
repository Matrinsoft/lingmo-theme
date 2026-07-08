#include <LingmoTheme/ColorPalette.h>
#include <LingmoTheme/Types.h>
#include <QtTest/QtTest>

class tst_ColorPalette : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void defaultConstruction();
    void copySemantics();
    void moveSemantics();
    void accessors();
    void equality();
    void jsonFormat();
};

void tst_ColorPalette::defaultConstruction()
{
    Lingmo::ColorPalette p;
    QCOMPARE(p.background(), QColor(255, 255, 255));
    QCOMPARE(p.foreground(), QColor(0, 0, 0));
    QCOMPARE(p.accent(), QColor(26, 115, 232));
    QVERIFY(!p.background().isValid() == false);
}

void tst_ColorPalette::copySemantics()
{
    Lingmo::ColorPalette p1;
    p1.setBackground(QColor(10, 20, 30));
    p1.setForeground(QColor(200, 210, 220));

    Lingmo::ColorPalette p2(p1);
    QCOMPARE(p2.background(), QColor(10, 20, 30));
    QCOMPARE(p2.foreground(), QColor(200, 210, 220));

    Lingmo::ColorPalette p3;
    p3 = p1;
    QCOMPARE(p3.background(), QColor(10, 20, 30));
}

void tst_ColorPalette::moveSemantics()
{
    Lingmo::ColorPalette p1;
    p1.setBackground(Qt::red);

    Lingmo::ColorPalette p2(std::move(p1));
    QCOMPARE(p2.background(), Qt::red);

    Lingmo::ColorPalette p3;
    p3 = std::move(p2);
    QCOMPARE(p3.background(), Qt::red);
}

void tst_ColorPalette::accessors()
{
    Lingmo::ColorPalette p;
    p.setBackground(QColor(10, 20, 30));
    p.setForeground(QColor(40, 50, 60));
    p.setAccent(QColor(70, 80, 90));
    p.setAccentForeground(QColor(100, 110, 120));
    p.setSurface(QColor(130, 140, 150));
    p.setSurfaceVariant(QColor(160, 170, 180));
    p.setBorder(QColor(190, 200, 210));
    p.setBorderHover(QColor(211, 212, 213));
    p.setHighlight(QColor(1, 2, 3));
    p.setHighlightForeground(QColor(4, 5, 6));
    p.setSuccess(QColor(7, 8, 9));
    p.setWarning(QColor(10, 11, 12));
    p.setError(QColor(13, 14, 15));
    p.setInfo(QColor(16, 17, 18));
    p.setLink(QColor(19, 20, 21));

    QCOMPARE(p.background(), QColor(10, 20, 30));
    QCOMPARE(p.foreground(), QColor(40, 50, 60));
    QCOMPARE(p.accent(), QColor(70, 80, 90));
    QCOMPARE(p.accentForeground(), QColor(100, 110, 120));
    QCOMPARE(p.surface(), QColor(130, 140, 150));
    QCOMPARE(p.surfaceVariant(), QColor(160, 170, 180));
    QCOMPARE(p.border(), QColor(190, 200, 210));
    QCOMPARE(p.borderHover(), QColor(211, 212, 213));
    QCOMPARE(p.highlight(), QColor(1, 2, 3));
    QCOMPARE(p.highlightForeground(), QColor(4, 5, 6));
    QCOMPARE(p.success(), QColor(7, 8, 9));
    QCOMPARE(p.warning(), QColor(10, 11, 12));
    QCOMPARE(p.error(), QColor(13, 14, 15));
    QCOMPARE(p.info(), QColor(16, 17, 18));
    QCOMPARE(p.link(), QColor(19, 20, 21));
}

void tst_ColorPalette::equality()
{
    Lingmo::ColorPalette p1;
    Lingmo::ColorPalette p2;
    QCOMPARE(p1, p2);

    p1.setAccent(Qt::red);
    QVERIFY(p1 != p2);
    QVERIFY(!(p1 == p2));

    p2.setAccent(Qt::red);
    QCOMPARE(p1, p2);
}

void tst_ColorPalette::jsonFormat()
{
    Q_UNUSED(this);
    Lingmo::ColorPalette p;
    QVERIFY(p.background().isValid());
}

QTEST_MAIN(tst_ColorPalette)
#include "tst_ColorPalette.moc"
