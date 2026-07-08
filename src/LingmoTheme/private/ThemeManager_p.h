#pragma once

#include <LingmoTheme/Theme.h>
#include <QHash>
#include <QString>
#include <memory>

namespace Lingmo {

class ThemeManagerPrivate
{
public:
    static ThemeManagerPrivate *instance();

    Theme *globalTheme = nullptr;
    QHash<QString, Theme *> themes;
    QString defaultThemeName = QStringLiteral("default");
};

} // namespace Lingmo
