#pragma once

#include <LingmoTheme/LingmoThemeExport.h>
#include <LingmoTheme/Types.h>
#include <LingmoTheme/ColorPalette.h>
#include <LingmoTheme/Typography.h>
#include <LingmoTheme/Metrics.h>
#include <QObject>
#include <QColor>
#include <QString>
#include <memory>

namespace Lingmo {

class ThemePrivate;

class LINGMOTHEME_EXPORT Theme : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QColor accentColor READ accentColor WRITE setAccentColor NOTIFY accentColorChanged)
    Q_PROPERTY(ColorScheme colorScheme READ colorScheme WRITE setColorScheme NOTIFY colorSchemeChanged)
    Q_PROPERTY(QString themeName READ themeName WRITE setThemeName NOTIFY themeNameChanged)
    Q_PROPERTY(ColorPalette palette READ palette WRITE setPalette NOTIFY paletteChanged)
    Q_PROPERTY(Typography typography READ typography WRITE setTypography NOTIFY typographyChanged)
    Q_PROPERTY(Metrics metrics READ metrics WRITE setMetrics NOTIFY metricsChanged)

public:
    static Theme *instance();
    static void setInstance(Theme *theme);

    explicit Theme(QObject *parent = nullptr);
    ~Theme() override;

    QColor accentColor() const;
    void setAccentColor(const QColor &color);

    ColorScheme colorScheme() const;
    void setColorScheme(ColorScheme scheme);

    QString themeName() const;
    void setThemeName(const QString &name);

    ColorPalette palette() const;
    void setPalette(const ColorPalette &palette);

    Typography typography() const;
    void setTypography(const Typography &typography);

    Metrics metrics() const;
    void setMetrics(const Metrics &metrics);

    CornerRadii cornerRadii(int level = 0) const;
    ShadowDefinition shadow(ElevationLevel level) const;
    AnimationSpec animation(const QString &name) const;

    bool loadFromFile(const QString &path);
    bool loadFromDir(const QString &dirPath);

Q_SIGNALS:
    void accentColorChanged();
    void colorSchemeChanged();
    void themeNameChanged();
    void paletteChanged();
    void typographyChanged();
    void metricsChanged();
    void themeChanged();

private:
    std::unique_ptr<ThemePrivate> d;
};

} // namespace Lingmo
