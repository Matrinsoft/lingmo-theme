#pragma once

#include <LingmoTheme/Metrics.h>
#include <QHash>

namespace Lingmo {

class MetricsPrivate
{
public:
    QHash<int, qreal> spacings;
    QHash<int, CornerRadii> radii;
    QHash<ElevationLevel, ShadowDefinition> shadows;
    QHash<QString, AnimationSpec> animations;
};

} // namespace Lingmo
