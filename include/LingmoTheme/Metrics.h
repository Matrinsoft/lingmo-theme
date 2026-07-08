#pragma once

#include <LingmoTheme/LingmoThemeExport.h>
#include <LingmoTheme/Types.h>
#include <QHash>
#include <QDebug>
#include <QMetaType>
#include <memory>

namespace Lingmo {

class MetricsPrivate;

class LINGMOTHEME_EXPORT Metrics
{
public:
    Metrics();
    Metrics(const Metrics &other);
    Metrics(Metrics &&other) noexcept;
    ~Metrics();

    Metrics &operator=(const Metrics &other);
    Metrics &operator=(Metrics &&other) noexcept;

    bool operator==(const Metrics &o) const;
    bool operator!=(const Metrics &o) const { return !(*this == o); }

    qreal spacing(int level = 0) const;
    void setSpacing(int level, qreal value);

    qreal spacingXXSmall() const;
    qreal spacingXSmall() const;
    qreal spacingSmall() const;
    qreal spacingMedium() const;
    qreal spacingLarge() const;
    qreal spacingXLarge() const;
    qreal spacingXXLarge() const;

    CornerRadii cornerRadii(int level = 0) const;
    void setCornerRadii(int level, const CornerRadii &radii);

    ShadowDefinition shadow(ElevationLevel level) const;
    void setShadow(ElevationLevel level, const ShadowDefinition &shadow);

    AnimationSpec animation(const QString &name) const;
    void setAnimation(const QString &name, const AnimationSpec &spec);

private:
    std::unique_ptr<MetricsPrivate> d;
};

inline QDebug operator<<(QDebug d, const Metrics &m)
{
    d << "Metrics(spacing-medium=" << m.spacingMedium() << ")";
    return d;
}

} // namespace Lingmo

Q_DECLARE_METATYPE(Lingmo::Metrics)
