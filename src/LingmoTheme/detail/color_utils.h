#pragma once

#include <QColor>
#include <QtMath>

namespace Lingmo {
namespace detail {

inline qreal relativeLuminance(const QColor &c)
{
    auto srgb = [](qreal v) -> qreal {
        v /= 255.0;
        return (v <= 0.04045) ? (v / 12.92) : qPow((v + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * srgb(c.red()) + 0.7152 * srgb(c.green()) + 0.0722 * srgb(c.blue());
}

inline qreal contrastRatio(const QColor &a, const QColor &b)
{
    qreal l1 = relativeLuminance(a);
    qreal l2 = relativeLuminance(b);
    if (l1 < l2) qSwap(l1, l2);
    return (l1 + 0.05) / (l2 + 0.05);
}

inline QColor blend(const QColor &fg, const QColor &bg, qreal alpha)
{
    return QColor(
        static_cast<int>(fg.red()   * alpha + bg.red()   * (1 - alpha)),
        static_cast<int>(fg.green() * alpha + bg.green() * (1 - alpha)),
        static_cast<int>(fg.blue()  * alpha + bg.blue()  * (1 - alpha)),
        static_cast<int>(fg.alpha() * alpha + bg.alpha() * (1 - alpha))
    );
}

} // namespace detail
} // namespace Lingmo
