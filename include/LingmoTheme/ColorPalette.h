#pragma once

#include <LingmoTheme/LingmoThemeExport.h>
#include <QColor>
#include <QMetaType>
#include <QDebug>
#include <memory>

namespace Lingmo {

class ColorPalettePrivate;

class LINGMOTHEME_EXPORT ColorPalette
{
public:
    ColorPalette();
    ColorPalette(const ColorPalette &other);
    ColorPalette(ColorPalette &&other) noexcept;
    ~ColorPalette();

    ColorPalette &operator=(const ColorPalette &other);
    ColorPalette &operator=(ColorPalette &&other) noexcept;

    bool operator==(const ColorPalette &o) const;
    bool operator!=(const ColorPalette &o) const { return !(*this == o); }

    QColor background() const;
    void setBackground(const QColor &color);

    QColor foreground() const;
    void setForeground(const QColor &color);

    QColor accent() const;
    void setAccent(const QColor &color);

    QColor accentForeground() const;
    void setAccentForeground(const QColor &color);

    QColor surface() const;
    void setSurface(const QColor &color);

    QColor surfaceVariant() const;
    void setSurfaceVariant(const QColor &color);

    QColor border() const;
    void setBorder(const QColor &color);

    QColor borderHover() const;
    void setBorderHover(const QColor &color);

    QColor highlight() const;
    void setHighlight(const QColor &color);

    QColor highlightForeground() const;
    void setHighlightForeground(const QColor &color);

    QColor success() const;
    void setSuccess(const QColor &color);

    QColor warning() const;
    void setWarning(const QColor &color);

    QColor error() const;
    void setError(const QColor &color);

    QColor info() const;
    void setInfo(const QColor &color);

    QColor link() const;
    void setLink(const QColor &color);

private:
    std::unique_ptr<ColorPalettePrivate> d;
};

inline QDebug operator<<(QDebug d, const ColorPalette &p)
{
    d << "ColorPalette(bg=" << p.background()
      << " fg=" << p.foreground()
      << " accent=" << p.accent()
      << ")";
    return d;
}

} // namespace Lingmo

Q_DECLARE_METATYPE(Lingmo::ColorPalette)
