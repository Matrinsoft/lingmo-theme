#pragma once

#include <LingmoTheme/ColorPalette.h>
#include <QColor>

namespace Lingmo {

struct ColorSet {
    QColor background;
    QColor foreground;
    QColor accent;
    QColor accentForeground;
    QColor surface;
    QColor surfaceVariant;
    QColor border;
    QColor borderHover;
    QColor highlight;
    QColor highlightForeground;
    QColor success;
    QColor warning;
    QColor error;
    QColor info;
    QColor link;

    bool operator==(const ColorSet &o) const
    {
        return background == o.background
            && foreground == o.foreground
            && accent == o.accent
            && accentForeground == o.accentForeground
            && surface == o.surface
            && surfaceVariant == o.surfaceVariant
            && border == o.border
            && borderHover == o.borderHover
            && highlight == o.highlight
            && highlightForeground == o.highlightForeground
            && success == o.success
            && warning == o.warning
            && error == o.error
            && info == o.info
            && link == o.link;
    }
};

class ColorPalettePrivate
{
public:
    ColorSet data;
};

} // namespace Lingmo
