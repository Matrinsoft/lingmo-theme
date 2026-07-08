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

#define DEFINE_COLOR_ACCESSOR(name, field)   \
    QColor ColorPalette::name() const { return d->data.field; } \
    void ColorPalette::set##name(const QColor &c) { d->data.field = c; }

DEFINE_COLOR_ACCESSOR(background, background)
DEFINE_COLOR_ACCESSOR(foreground, foreground)
DEFINE_COLOR_ACCESSOR(accent, accent)
DEFINE_COLOR_ACCESSOR(accentForeground, accentForeground)
DEFINE_COLOR_ACCESSOR(surface, surface)
DEFINE_COLOR_ACCESSOR(surfaceVariant, surfaceVariant)
DEFINE_COLOR_ACCESSOR(border, border)
DEFINE_COLOR_ACCESSOR(borderHover, borderHover)
DEFINE_COLOR_ACCESSOR(highlight, highlight)
DEFINE_COLOR_ACCESSOR(highlightForeground, highlightForeground)
DEFINE_COLOR_ACCESSOR(success, success)
DEFINE_COLOR_ACCESSOR(warning, warning)
DEFINE_COLOR_ACCESSOR(error, error)
DEFINE_COLOR_ACCESSOR(info, info)
DEFINE_COLOR_ACCESSOR(link, link)

} // namespace Lingmo
