#include <LingmoTheme/ColorPalette.h>
#include <private/ColorPalette_p.h>

namespace Lingmo {

ColorPalette::ColorPalette()
    : d(std::make_unique<ColorPalettePrivate>())
{
    d->data.background        = QColor(255, 255, 255);
    d->data.foreground        = QColor(0, 0, 0);
    d->data.accent            = QColor(26, 115, 232);
    d->data.accentForeground  = QColor(255, 255, 255);
    d->data.surface           = QColor(245, 245, 245);
    d->data.surfaceVariant    = QColor(232, 234, 237);
    d->data.border            = QColor(218, 220, 224);
    d->data.borderHover       = QColor(189, 193, 198);
    d->data.highlight         = QColor(210, 227, 252);
    d->data.highlightForeground = QColor(0, 0, 0);
    d->data.success           = QColor(52, 168, 83);
    d->data.warning           = QColor(251, 188, 4);
    d->data.error             = QColor(234, 67, 53);
    d->data.info              = QColor(66, 133, 244);
    d->data.link              = QColor(26, 115, 232);
}

ColorPalette::ColorPalette(const ColorPalette &other)
    : d(std::make_unique<ColorPalettePrivate>(*other.d)) {}

ColorPalette::ColorPalette(ColorPalette &&other) noexcept
    : d(std::move(other.d)) {}

ColorPalette::~ColorPalette() = default;

ColorPalette &ColorPalette::operator=(const ColorPalette &other)
{
    if (this != &other) *d = *other.d;
    return *this;
}

ColorPalette &ColorPalette::operator=(ColorPalette &&other) noexcept
{
    d = std::move(other.d);
    return *this;
}

bool ColorPalette::operator==(const ColorPalette &o) const
{
    return d->data == o.d->data;
}

#define COLOR_GETSET(T, field) \
    QColor ColorPalette::T() const { return d->data.field; } \
    void ColorPalette::set##T(const QColor &c) { d->data.field = c; }

COLOR_GETSET(background, background)
COLOR_GETSET(foreground, foreground)
COLOR_GETSET(accent, accent)
COLOR_GETSET(accentForeground, accentForeground)
COLOR_GETSET(surface, surface)
COLOR_GETSET(surfaceVariant, surfaceVariant)
COLOR_GETSET(border, border)
COLOR_GETSET(borderHover, borderHover)
COLOR_GETSET(highlight, highlight)
COLOR_GETSET(highlightForeground, highlightForeground)
COLOR_GETSET(success, success)
COLOR_GETSET(warning, warning)
COLOR_GETSET(error, error)
COLOR_GETSET(info, info)
COLOR_GETSET(link, link)

} // namespace Lingmo
