#include <LingmoTheme/Typography.h>
#include <private/Typography_p.h>

namespace Lingmo {

Typography::Typography()
    : d(std::make_unique<TypographyPrivate>())
{
    d->fonts[FontRole::Body] = {QStringLiteral("Noto Sans CJK SC"), 14, QFont::Normal, 1.5};
    d->fonts[FontRole::Heading] = {QStringLiteral("Noto Sans CJK SC"), 20, QFont::Bold, 1.3};
    d->fonts[FontRole::Caption] = {QStringLiteral("Noto Sans CJK SC"), 12, QFont::Normal, 1.4};
    d->fonts[FontRole::Monospace] = {QStringLiteral("JetBrains Mono"), 13, QFont::Normal, 1.4};
    d->fonts[FontRole::UI] = {QStringLiteral("Noto Sans CJK SC"), 14, QFont::Normal, 1.4};
    d->fonts[FontRole::Display] = {QStringLiteral("Noto Sans CJK SC"), 34, QFont::Light, 1.2};
}

Typography::Typography(const Typography &other)
    : d(std::make_unique<TypographyPrivate>(*other.d)) {}

Typography::Typography(Typography &&other) noexcept
    : d(std::move(other.d)) {}

Typography::~Typography() = default;

Typography &Typography::operator=(const Typography &other)
{
    if (this != &other) *d = *other.d;
    return *this;
}

Typography &Typography::operator=(Typography &&other) noexcept
{
    d = std::move(other.d);
    return *this;
}

bool Typography::operator==(const Typography &o) const
{
    return d->fonts == o.d->fonts;
}

FontDefinition Typography::font(FontRole role) const
{
    return d->fonts.value(role, d->fonts.value(FontRole::Body));
}

void Typography::setFont(FontRole role, const FontDefinition &font)
{
    d->fonts[role] = font;
}

QHash<FontRole, FontDefinition> Typography::allFonts() const
{
    return d->fonts;
}

void Typography::setAllFonts(const QHash<FontRole, FontDefinition> &fonts)
{
    d->fonts = fonts;
}

} // namespace Lingmo
