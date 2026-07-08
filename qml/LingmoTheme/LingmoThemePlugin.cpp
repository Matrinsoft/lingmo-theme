#include <LingmoTheme/Theme.h>
#include <LingmoTheme/ColorPalette.h>
#include <LingmoTheme/Typography.h>
#include <LingmoTheme/Metrics.h>
#include <LingmoTheme/Types.h>

#include <QtQml/qqml.h>
#include <QtQml/QQmlExtensionPlugin>

namespace Lingmo {

class LingmoThemePlugin : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)

public:
    void registerTypes(const char *uri) override
    {
        Q_ASSERT(QLatin1String(uri) == QLatin1String("LingmoTheme"));

        qmlRegisterSingletonType<Theme>(uri, 1, 0, "Theme",
            [](QQmlEngine *, QJSEngine *) -> QObject * {
                return Theme::instance();
            });
    }
};

} // namespace Lingmo

#include "LingmoThemePlugin.moc"
