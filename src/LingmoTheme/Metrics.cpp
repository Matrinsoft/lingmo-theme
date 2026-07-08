#include <LingmoTheme/Metrics.h>
#include <private/Metrics_p.h>

namespace Lingmo {

Metrics::Metrics()
    : d(std::make_unique<MetricsPrivate>())
{
    d->spacings[0] = 0;
    d->spacings[1] = 4;
    d->spacings[2] = 8;
    d->spacings[3] = 12;
    d->spacings[4] = 16;
    d->spacings[5] = 20;
    d->spacings[6] = 24;
    d->spacings[7] = 32;
    d->spacings[8] = 40;
    d->spacings[9] = 48;
    d->spacings[10] = 64;

    d->radii[0] = CornerRadii(0);
    d->radii[1] = CornerRadii(4);
    d->radii[2] = CornerRadii(8);
    d->radii[3] = CornerRadii(12);
    d->radii[4] = CornerRadii(16);

    d->shadows[ElevationLevel::Level0]  = ShadowDefinition(QColor(0,0,0,0),   0,  0, 0);
    d->shadows[ElevationLevel::Level1]  = ShadowDefinition(QColor(0,0,0,51),  4,  0, 2);
    d->shadows[ElevationLevel::Level2]  = ShadowDefinition(QColor(0,0,0,76),  8,  0, 4);
    d->shadows[ElevationLevel::Level3]  = ShadowDefinition(QColor(0,0,0,89), 12,  0, 6);
    d->shadows[ElevationLevel::Level4]  = ShadowDefinition(QColor(0,0,0,102), 16, 0, 8);
    d->shadows[ElevationLevel::Level8]  = ShadowDefinition(QColor(0,0,0,114), 24, 0, 12);
    d->shadows[ElevationLevel::Level12] = ShadowDefinition(QColor(0,0,0,127), 32, 0, 16);

    d->animations[QStringLiteral("fast")]     = AnimationSpec(100,  QStringLiteral("easeOutQuad"));
    d->animations[QStringLiteral("normal")]   = AnimationSpec(200,  QStringLiteral("easeInOutQuad"));
    d->animations[QStringLiteral("slow")]     = AnimationSpec(350,  QStringLiteral("easeInOutQuad"));
    d->animations[QStringLiteral("theme")]    = AnimationSpec(500,  QStringLiteral("easeOutQuint"));
}

Metrics::Metrics(const Metrics &other)
    : d(std::make_unique<MetricsPrivate>(*other.d)) {}

Metrics::Metrics(Metrics &&other) noexcept
    : d(std::move(other.d)) {}

Metrics::~Metrics() = default;

Metrics &Metrics::operator=(const Metrics &other)
{
    if (this != &other) *d = *other.d;
    return *this;
}

Metrics &Metrics::operator=(Metrics &&other) noexcept
{
    d = std::move(other.d);
    return *this;
}

bool Metrics::operator==(const Metrics &o) const
{
    return d->spacings == o.d->spacings
        && d->radii == o.d->radii
        && d->shadows == o.d->shadows
        && d->animations == o.d->animations;
}

qreal Metrics::spacing(int level) const
{
    return d->spacings.value(level, 8);
}

void Metrics::setSpacing(int level, qreal value)
{
    d->spacings[level] = value;
}

#define SPACING_ACCESSOR(name, level) \
    qreal Metrics::name() const { return spacing(level); }

SPACING_ACCESSOR(spacingXXSmall, 1)
SPACING_ACCESSOR(spacingXSmall,  2)
SPACING_ACCESSOR(spacingSmall,   3)
SPACING_ACCESSOR(spacingMedium,  4)
SPACING_ACCESSOR(spacingLarge,   5)
SPACING_ACCESSOR(spacingXLarge,  6)
SPACING_ACCESSOR(spacingXXLarge, 7)

CornerRadii Metrics::cornerRadii(int level) const
{
    return d->radii.value(level, CornerRadii(0));
}

void Metrics::setCornerRadii(int level, const CornerRadii &radii)
{
    d->radii[level] = radii;
}

ShadowDefinition Metrics::shadow(ElevationLevel level) const
{
    return d->shadows.value(level, ShadowDefinition());
}

void Metrics::setShadow(ElevationLevel level, const ShadowDefinition &shadow)
{
    d->shadows[level] = shadow;
}

AnimationSpec Metrics::animation(const QString &name) const
{
    return d->animations.value(name, AnimationSpec());
}

void Metrics::setAnimation(const QString &name, const AnimationSpec &spec)
{
    d->animations[name] = spec;
}

} // namespace Lingmo
