#pragma once

#include <LingmoTheme/Typography.h>
#include <QHash>

namespace Lingmo {

class TypographyPrivate
{
public:
    QHash<FontRole, FontDefinition> fonts;
};

} // namespace Lingmo
