#pragma once

#include <LingmoTheme/Theme.h>
#include <LingmoTheme/ColorPalette.h>
#include <LingmoTheme/Typography.h>
#include <LingmoTheme/Metrics.h>
#include <QColor>
#include <QString>

namespace Lingmo {

class ThemeManagerPrivate;

class ThemePrivate
{
public:
    QColor accentColor{QColor(26, 115, 232)};
    ColorScheme colorScheme = ColorScheme::Light;
    QString themeName = QStringLiteral("default");

    ColorPalette palette;
    Typography typography;
    Metrics metrics;

    void ensureDefaults();
};

} // namespace Lingmo
