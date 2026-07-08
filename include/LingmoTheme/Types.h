#pragma once

#include <LingmoTheme/LingmoThemeExport.h>
#include <QColor>
#include <QString>
#include <QMetaType>
#include <QDebug>
#include <cstdint>

namespace Lingmo {

enum class LINGMOTHEME_EXPORT ColorScheme : uint8_t {
    Light,
    Dark,
    HighContrast
};

enum class LINGMOTHEME_EXPORT FontRole : uint8_t {
    Body,
    Heading,
    Caption,
    Monospace,
    UI,
    Display
};

enum class LINGMOTHEME_EXPORT ElevationLevel : uint8_t {
    Level0  = 0,
    Level1  = 1,
    Level2  = 2,
    Level3  = 3,
    Level4  = 4,
    Level5  = 5,
    Level6  = 6,
    Level8  = 8,
    Level12 = 12,
    Level16 = 16,
    Level24 = 24
};

struct LINGMOTHEME_EXPORT CornerRadii {
    qreal topLeft     = 0;
    qreal topRight    = 0;
    qreal bottomRight = 0;
    qreal bottomLeft  = 0;

    CornerRadii() = default;
    CornerRadii(qreal uniform)
        : topLeft(uniform), topRight(uniform), bottomRight(uniform), bottomLeft(uniform) {}
    CornerRadii(qreal tl, qreal tr, qreal br, qreal bl)
        : topLeft(tl), topRight(tr), bottomRight(br), bottomLeft(bl) {}

    bool operator==(const CornerRadii &o) const
    {
        return qFuzzyCompare(topLeft, o.topLeft)
            && qFuzzyCompare(topRight, o.topRight)
            && qFuzzyCompare(bottomRight, o.bottomRight)
            && qFuzzyCompare(bottomLeft, o.bottomLeft);
    }
    bool operator!=(const CornerRadii &o) const { return !(*this == o); }
};

inline QDebug operator<<(QDebug d, const CornerRadii &r)
{
    d << "CornerRadii(" << r.topLeft << r.topRight << r.bottomRight << r.bottomLeft << ")";
    return d;
}

struct LINGMOTHEME_EXPORT ShadowDefinition {
    QColor color{Qt::black};
    qreal  blurRadius  = 0;
    qreal  offsetX     = 0;
    qreal  offsetY     = 0;
    qreal  spread      = 0;

    ShadowDefinition() = default;
    ShadowDefinition(const QColor &c, qreal blur, qreal ox, qreal oy, qreal sp = 0)
        : color(c), blurRadius(blur), offsetX(ox), offsetY(oy), spread(sp) {}

    bool operator==(const ShadowDefinition &o) const
    {
        return color == o.color
            && qFuzzyCompare(blurRadius, o.blurRadius)
            && qFuzzyCompare(offsetX, o.offsetX)
            && qFuzzyCompare(offsetY, o.offsetY)
            && qFuzzyCompare(spread, o.spread);
    }
    bool operator!=(const ShadowDefinition &o) const { return !(*this == o); }
};

inline QDebug operator<<(QDebug d, const ShadowDefinition &s)
{
    d << "ShadowDefinition(" << s.color << s.blurRadius << s.offsetX << s.offsetY << s.spread << ")";
    return d;
}

struct LINGMOTHEME_EXPORT AnimationSpec {
    qreal  duration  = 200;
    QString easing   = QStringLiteral("easeInOutQuad");
    qreal  delay     = 0;

    AnimationSpec() = default;
    AnimationSpec(qreal d, const QString &e, qreal dl = 0)
        : duration(d), easing(e), delay(dl) {}

    bool operator==(const AnimationSpec &o) const
    {
        return qFuzzyCompare(duration, o.duration)
            && easing == o.easing
            && qFuzzyCompare(delay, o.delay);
    }
    bool operator!=(const AnimationSpec &o) const { return !(*this == o); }
};

inline QDebug operator<<(QDebug d, const AnimationSpec &a)
{
    d << "AnimationSpec(" << a.duration << a.easing << a.delay << ")";
    return d;
}

} // namespace Lingmo

Q_DECLARE_METATYPE(Lingmo::ColorScheme)
Q_DECLARE_METATYPE(Lingmo::FontRole)
Q_DECLARE_METATYPE(Lingmo::CornerRadii)
Q_DECLARE_METATYPE(Lingmo::ShadowDefinition)
Q_DECLARE_METATYPE(Lingmo::AnimationSpec)
