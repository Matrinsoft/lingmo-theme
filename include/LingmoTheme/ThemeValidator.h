#pragma once

#include <LingmoTheme/LingmoThemeExport.h>
#include <QString>
#include <QStringList>
#include <QJsonObject>

namespace Lingmo {

struct LINGMOTHEME_EXPORT ValidationResult {
    bool valid = true;
    QStringList errors;
    QStringList warnings;

    void addError(const QString &msg);
    void addWarning(const QString &msg);
};

LINGMOTHEME_EXPORT ValidationResult validateThemeJson(const QJsonObject &root);
LINGMOTHEME_EXPORT ValidationResult validateThemeFile(const QString &path);

class LINGMOTHEME_EXPORT ThemeValidator
{
public:
    explicit ThemeValidator(const QJsonObject &schema = QJsonObject());

    ValidationResult validate(const QJsonObject &root) const;
    ValidationResult validateFile(const QString &path) const;

    static QStringList requiredTopLevelKeys();
    static bool isValidColor(const QString &str);
    static bool isInRange(qreal value, qreal min, qreal max);

private:
    QJsonObject m_schema;
};

} // namespace Lingmo
