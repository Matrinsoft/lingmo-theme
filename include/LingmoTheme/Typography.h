#pragma once

#include <LingmoTheme/LingmoThemeExport.h>
#include <LingmoTheme/Types.h>
#include <QString>
#include <QFont>
#include <QHash>
#include <QDebug>
#include <QMetaType>
#include <memory>

namespace Lingmo {

class TypographyPrivate;

struct LINGMOTHEME_EXPORT FontDefinition {
    QString family     = QStringLiteral("sans-serif");
    qreal   pointSize  = 14;
    int     weight     = QFont::Normal;
    qreal   lineHeight = 1.4;
    QChar   letterSpacing = QChar(0);

    bool operator==(const FontDefinition &o) const
    {
        return family == o.family
            && qFuzzyCompare(pointSize, o.pointSize)
            && weight == o.weight
            && qFuzzyCompare(lineHeight, o.lineHeight);
    }
    bool operator!=(const FontDefinition &o) const { return !(*this == o); }
};

inline QDebug operator<<(QDebug d, const FontDefinition &f)
{
    d << "FontDefinition(" << f.family << f.pointSize << f.weight << f.lineHeight << ")";
    return d;
}

class LINGMOTHEME_EXPORT Typography
{
public:
    Typography();
    Typography(const Typography &other);
    Typography(Typography &&other) noexcept;
    ~Typography();

    Typography &operator=(const Typography &other);
    Typography &operator=(Typography &&other) noexcept;

    bool operator==(const Typography &o) const;
    bool operator!=(const Typography &o) const { return !(*this == o); }

    FontDefinition font(FontRole role) const;
    void setFont(FontRole role, const FontDefinition &font);

    QHash<FontRole, FontDefinition> allFonts() const;
    void setAllFonts(const QHash<FontRole, FontDefinition> &fonts);

private:
    std::unique_ptr<TypographyPrivate> d;
};

inline QDebug operator<<(QDebug d, const Typography &t)
{
    d << "Typography(" << t.font(FontRole::Body).family << ")";
    return d;
}

} // namespace Lingmo

Q_DECLARE_METATYPE(Lingmo::Typography)
Q_DECLARE_METATYPE(Lingmo::FontDefinition)
