#include <LingmoTheme/ThemeValidator.h>
#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <cstdio>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTextStream out(stdout);
    QTextStream err(stderr);

    QStringList args = app.arguments();
    if (args.size() < 2) {
        err << "Usage: lingmo-theme-validator <theme.json>\n";
        return 1;
    }

    QString path = args.at(1);
    Lingmo::ValidationResult result = Lingmo::validateThemeFile(path);

    if (result.valid) {
        out << "VALID: " << path << "\n";
    } else {
        out << "INVALID: " << path << "\n";
    }

    for (const auto &e : result.errors) {
        out << "  ERROR: " << e << "\n";
    }
    for (const auto &w : result.warnings) {
        out << "  WARN:  " << w << "\n";
    }

    return result.valid ? 0 : 1;
}
