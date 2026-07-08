#include <LingmoTheme/Theme.h>
#include <LingmoTheme/ColorPalette.h>
#include <LingmoTheme/Typography.h>
#include <LingmoTheme/Metrics.h>
#include <LingmoTheme/Types.h>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QVariantMap>
#include <QColor>

static QVariantMap colorPaletteToMap(const Lingmo::ColorPalette &p)
{
    return {
        {QStringLiteral("background"),        p.background().name(QColor::HexArgb)},
        {QStringLiteral("foreground"),        p.foreground().name(QColor::HexArgb)},
        {QStringLiteral("accent"),            p.accent().name(QColor::HexArgb)},
        {QStringLiteral("accentForeground"),  p.accentForeground().name(QColor::HexArgb)},
        {QStringLiteral("surface"),           p.surface().name(QColor::HexArgb)},
        {QStringLiteral("surfaceVariant"),    p.surfaceVariant().name(QColor::HexArgb)},
        {QStringLiteral("border"),            p.border().name(QColor::HexArgb)},
        {QStringLiteral("borderHover"),       p.borderHover().name(QColor::HexArgb)},
        {QStringLiteral("highlight"),         p.highlight().name(QColor::HexArgb)},
        {QStringLiteral("highlightForeground"), p.highlightForeground().name(QColor::HexArgb)},
        {QStringLiteral("success"),           p.success().name(QColor::HexArgb)},
        {QStringLiteral("warning"),           p.warning().name(QColor::HexArgb)},
        {QStringLiteral("error"),             p.error().name(QColor::HexArgb)},
        {QStringLiteral("info"),              p.info().name(QColor::HexArgb)},
        {QStringLiteral("link"),              p.link().name(QColor::HexArgb)}
    };
}

static QVariantList typographyToList(const Lingmo::Typography &t)
{
    QVariantList list;
    auto roles = {
        Lingmo::FontRole::Body, Lingmo::FontRole::Heading,
        Lingmo::FontRole::Caption, Lingmo::FontRole::Monospace,
        Lingmo::FontRole::UI, Lingmo::FontRole::Display
    };
    QStringList names = {QStringLiteral("body"), QStringLiteral("heading"),
                         QStringLiteral("caption"), QStringLiteral("monospace"),
                         QStringLiteral("ui"), QStringLiteral("display")};
    int i = 0;
    for (auto r : roles) {
        auto fd = t.font(r);
        list.append(QVariantMap{
            {QStringLiteral("name"), names[i++]},
            {QStringLiteral("family"), fd.family},
            {QStringLiteral("pointSize"), fd.pointSize},
            {QStringLiteral("weight"), fd.weight},
            {QStringLiteral("lineHeight"), fd.lineHeight}
        });
    }
    return list;
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    auto *theme = Lingmo::Theme::instance();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("colorPalette"),
        colorPaletteToMap(theme->palette()));
    engine.rootContext()->setContextProperty(QStringLiteral("fontRoles"),
        typographyToList(theme->typography()));
    engine.rootContext()->setContextProperty(QStringLiteral("themeMetrics"),
        QVariantMap{
            {QStringLiteral("spacing"), QVariantList{
                theme->metrics().spacingXXSmall(),
                theme->metrics().spacingXSmall(),
                theme->metrics().spacingSmall(),
                theme->metrics().spacingMedium(),
                theme->metrics().spacingLarge(),
                theme->metrics().spacingXLarge(),
                theme->metrics().spacingXXLarge()
            }},
            {QStringLiteral("radius"), QVariantList{
                theme->metrics().cornerRadii(0).topLeft,
                theme->metrics().cornerRadii(1).topLeft,
                theme->metrics().cornerRadii(2).topLeft,
                theme->metrics().cornerRadii(3).topLeft,
                theme->metrics().cornerRadii(4).topLeft
            }},
            {QStringLiteral("shadowLevel2"), theme->metrics().shadow(Lingmo::ElevationLevel::Level2).blurRadius},
            {QStringLiteral("animNormal"), theme->metrics().animation(QStringLiteral("normal")).duration}
        });

    engine.load(QStringLiteral("qrc:/main.qml"));

    return app.exec();
}
