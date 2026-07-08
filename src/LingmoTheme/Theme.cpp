#include <LingmoTheme/Theme.h>
#include <private/Theme_p.h>
#include <private/ThemeManager_p.h>
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QScopeGuard>

namespace Lingmo {

ThemeManagerPrivate *ThemeManagerPrivate::instance()
{
    static ThemeManagerPrivate mgr;
    return &mgr;
}

Theme *Theme::instance()
{
    auto *mgr = ThemeManagerPrivate::instance();
    if (!mgr->globalTheme) {
        mgr->globalTheme = new Theme();
    }
    return mgr->globalTheme;
}

void Theme::setInstance(Theme *theme)
{
    auto *mgr = ThemeManagerPrivate::instance();
    if (mgr->globalTheme && mgr->globalTheme != theme) {
        delete mgr->globalTheme;
    }
    mgr->globalTheme = theme;
}

Theme::Theme(QObject *parent)
    : QObject(parent)
    , d(std::make_unique<ThemePrivate>())
{
    d->ensureDefaults();
}

Theme::~Theme() = default;

void ThemePrivate::ensureDefaults()
{
    palette = ColorPalette();
    typography = Typography();
    metrics = Metrics();
}

QColor Theme::accentColor() const { return d->accentColor; }
void Theme::setAccentColor(const QColor &color)
{
    if (d->accentColor == color) return;
    d->accentColor = color;
    emit accentColorChanged();
    emit themeChanged();
}

ColorScheme Theme::colorScheme() const { return d->colorScheme; }
void Theme::setColorScheme(ColorScheme scheme)
{
    if (d->colorScheme == scheme) return;
    d->colorScheme = scheme;
    emit colorSchemeChanged();
    emit themeChanged();
}

QString Theme::themeName() const { return d->themeName; }
void Theme::setThemeName(const QString &name)
{
    if (d->themeName == name) return;
    d->themeName = name;
    emit themeNameChanged();
    emit themeChanged();
}

ColorPalette Theme::palette() const { return d->palette; }
void Theme::setPalette(const ColorPalette &palette)
{
    d->palette = palette;
    emit paletteChanged();
    emit themeChanged();
}

Typography Theme::typography() const { return d->typography; }
void Theme::setTypography(const Typography &typography)
{
    d->typography = typography;
    emit typographyChanged();
    emit themeChanged();
}

Metrics Theme::metrics() const { return d->metrics; }
void Theme::setMetrics(const Metrics &metrics)
{
    d->metrics = metrics;
    emit metricsChanged();
    emit themeChanged();
}

CornerRadii Theme::cornerRadii(int level) const
{
    return d->metrics.cornerRadii(level);
}

ShadowDefinition Theme::shadow(ElevationLevel level) const
{
    return d->metrics.shadow(level);
}

AnimationSpec Theme::animation(const QString &name) const
{
    return d->metrics.animation(name);
}

static bool parseColor(const QJsonValue &v, QColor &out)
{
    if (v.isString()) {
        auto parsed = QColor::fromString(v.toString());
        if (parsed.has_value()) {
            out = parsed.value();
            return true;
        }
        return false;
    }
    if (v.isArray()) {
        auto arr = v.toArray();
        if (arr.size() >= 3) {
            out = QColor(arr[0].toInt(), arr[1].toInt(), arr[2].toInt());
            if (arr.size() >= 4) out.setAlpha(arr[3].toInt());
            return true;
        }
    }
    return false;
}

bool Theme::loadFromFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return false;
    auto guard = qScopeGuard([&] { file.close(); });

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &err);
    if (err.error != QJsonParseError::NoError) return false;

    QJsonObject root = doc.object();

    if (root.contains(QStringLiteral("accentColor"))) {
        QColor c;
        if (parseColor(root.value(QStringLiteral("accentColor")), c))
            setAccentColor(c);
    }

    if (root.contains(QStringLiteral("colorScheme"))) {
        QString s = root.value(QStringLiteral("colorScheme")).toString();
        if (s == QStringLiteral("dark"))
            setColorScheme(ColorScheme::Dark);
        else if (s == QStringLiteral("highcontrast"))
            setColorScheme(ColorScheme::HighContrast);
        else
            setColorScheme(ColorScheme::Light);
    }

    if (root.contains(QStringLiteral("themeName"))) {
        setThemeName(root.value(QStringLiteral("themeName")).toString());
    }

    auto loadPalette = [&](const QJsonObject &obj) {
        ColorPalette p;
        QColor c;
        if (parseColor(obj.value(QStringLiteral("background")), c)) p.setBackground(c);
        if (parseColor(obj.value(QStringLiteral("foreground")), c)) p.setForeground(c);
        if (parseColor(obj.value(QStringLiteral("accent")), c)) p.setAccent(c);
        if (parseColor(obj.value(QStringLiteral("accentForeground")), c)) p.setAccentForeground(c);
        if (parseColor(obj.value(QStringLiteral("surface")), c)) p.setSurface(c);
        if (parseColor(obj.value(QStringLiteral("surfaceVariant")), c)) p.setSurfaceVariant(c);
        if (parseColor(obj.value(QStringLiteral("border")), c)) p.setBorder(c);
        if (parseColor(obj.value(QStringLiteral("borderHover")), c)) p.setBorderHover(c);
        if (parseColor(obj.value(QStringLiteral("highlight")), c)) p.setHighlight(c);
        if (parseColor(obj.value(QStringLiteral("highlightForeground")), c)) p.setHighlightForeground(c);
        if (parseColor(obj.value(QStringLiteral("success")), c)) p.setSuccess(c);
        if (parseColor(obj.value(QStringLiteral("warning")), c)) p.setWarning(c);
        if (parseColor(obj.value(QStringLiteral("error")), c)) p.setError(c);
        if (parseColor(obj.value(QStringLiteral("info")), c)) p.setInfo(c);
        if (parseColor(obj.value(QStringLiteral("link")), c)) p.setLink(c);
        setPalette(p);
    };

    if (root.contains(QStringLiteral("palette")) && root.value(QStringLiteral("palette")).isObject()) {
        loadPalette(root.value(QStringLiteral("palette")).toObject());
    }

    return true;
}

bool Theme::loadFromDir(const QString &dirPath)
{
    QDir dir(dirPath);
    if (!dir.exists()) return false;

    QStringList candidates = {
        QStringLiteral("theme.json"),
        QStringLiteral("theme.conf"),
        QStringLiteral("index.theme")
    };

    for (const auto &file : candidates) {
        if (dir.exists(file)) {
            return loadFromFile(dir.absoluteFilePath(file));
        }
    }

    return false;
}

} // namespace Lingmo
