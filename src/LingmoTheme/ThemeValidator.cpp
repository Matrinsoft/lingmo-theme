#include <LingmoTheme/ThemeValidator.h>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QRegularExpression>
#include <QSet>
#include <QColor>

namespace Lingmo {

void ValidationResult::addError(const QString &msg)
{
    valid = false;
    errors.append(msg);
}

void ValidationResult::addWarning(const QString &msg)
{
    warnings.append(msg);
}

static const QStringList s_requiredTopKeys = {
    QStringLiteral("palette")
};

static const QStringList s_paletteKeys = {
    QStringLiteral("background"),
    QStringLiteral("foreground"),
    QStringLiteral("accent"),
    QStringLiteral("accentForeground"),
    QStringLiteral("surface"),
    QStringLiteral("surfaceVariant"),
    QStringLiteral("border"),
    QStringLiteral("borderHover"),
    QStringLiteral("highlight"),
    QStringLiteral("highlightForeground"),
    QStringLiteral("success"),
    QStringLiteral("warning"),
    QStringLiteral("error"),
    QStringLiteral("info"),
    QStringLiteral("link")
};

QStringList ThemeValidator::requiredTopLevelKeys()
{
    return s_requiredTopKeys;
}

static const QRegularExpression &hexColorRE()
{
    static QRegularExpression re(QStringLiteral("^#[0-9a-fA-F]{6}([0-9a-fA-F]{2})?$"));
    return re;
}

bool ThemeValidator::isValidColor(const QString &str)
{
    if (hexColorRE().match(str).hasMatch()) return true;
    if (QColor::fromString(str).isValid()) return true;
    return false;
}

bool ThemeValidator::isInRange(qreal value, qreal min, qreal max)
{
    return value >= min && value <= max;
}

static bool isColorValue(const QJsonValue &v)
{
    if (v.isString()) return ThemeValidator::isValidColor(v.toString());
    if (v.isArray()) {
        auto arr = v.toArray();
        if (arr.size() < 3 || arr.size() > 4) return false;
        for (const auto &e : arr) {
            if (!e.isDouble()) return false;
            int val = static_cast<int>(e.toDouble());
            if (val < 0 || val > 255) return false;
        }
        return true;
    }
    return false;
}

static void validatePalette(const QJsonObject &palette, ValidationResult &result)
{
    for (const auto &key : s_paletteKeys) {
        if (palette.contains(key)) {
            if (!isColorValue(palette.value(key))) {
                result.addError(QStringLiteral("palette.%1: invalid color value").arg(key));
            }
        } else {
            result.addWarning(QStringLiteral("palette.%1: missing, will use default").arg(key));
        }
    }

    for (auto it = palette.begin(); it != palette.end(); ++it) {
        if (!s_paletteKeys.contains(it.key())) {
            result.addWarning(QStringLiteral("palette: unknown key '%1'").arg(it.key()));
        }
    }
}

static void validateTypography(const QJsonValue &v, ValidationResult &result)
{
    if (!v.isObject()) return;
    QJsonObject obj = v.toObject();

    QStringList validRoles = {
        QStringLiteral("body"), QStringLiteral("heading"),
        QStringLiteral("caption"), QStringLiteral("monospace"),
        QStringLiteral("ui"), QStringLiteral("display")
    };

    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (!validRoles.contains(it.key())) {
            result.addWarning(QStringLiteral("typography: unknown role '%1'").arg(it.key()));
            continue;
        }
        if (!it.value().isObject()) {
            result.addError(QStringLiteral("typography.%1: must be an object").arg(it.key()));
            continue;
        }
        QJsonObject font = it.value().toObject();

        if (font.contains(QStringLiteral("pointSize"))) {
            double ps = font.value(QStringLiteral("pointSize")).toDouble();
            if (!ThemeValidator::isInRange(ps, 4, 999))
                result.addError(QStringLiteral("typography.%1.pointSize: out of range [4..999]").arg(it.key()));
        }
        if (font.contains(QStringLiteral("weight"))) {
            int w = font.value(QStringLiteral("weight")).toInt();
            if (!ThemeValidator::isInRange(w, 100, 1000))
                result.addError(QStringLiteral("typography.%1.weight: out of range [100..1000]").arg(it.key()));
        }
        if (font.contains(QStringLiteral("lineHeight"))) {
            double lh = font.value(QStringLiteral("lineHeight")).toDouble();
            if (!ThemeValidator::isInRange(lh, 0.5, 5))
                result.addError(QStringLiteral("typography.%1.lineHeight: out of range [0.5..5.0]").arg(it.key()));
        }
    }
}

static void validateSpacing(const QJsonValue &v, ValidationResult &result)
{
    if (!v.isObject()) return;
    QJsonObject obj = v.toObject();
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        bool ok = false;
        int level = it.key().toInt(&ok);
        if (!ok) {
            result.addWarning(QStringLiteral("spacing: key '%1' is not an integer level").arg(it.key()));
            continue;
        }
        if (!it.value().isDouble() || it.value().toDouble() < 0) {
            result.addError(QStringLiteral("spacing.%1: must be a non-negative number").arg(it.key()));
        }
    }
}

static void validateRadius(const QJsonValue &v, ValidationResult &result)
{
    if (!v.isObject()) return;
    QJsonObject obj = v.toObject();
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (it.value().isDouble()) {
            if (it.value().toDouble() < 0)
                result.addError(QStringLiteral("radius.%1: must be non-negative").arg(it.key()));
        } else if (it.value().isObject()) {
            QJsonObject r = it.value().toObject();
            for (const auto &k : {QStringLiteral("topLeft"), QStringLiteral("topRight"),
                                  QStringLiteral("bottomRight"), QStringLiteral("bottomLeft")}) {
                if (r.contains(k) && r.value(k).toDouble() < 0)
                    result.addError(QStringLiteral("radius.%1.%2: must be non-negative").arg(it.key(), k));
            }
        } else {
            result.addError(QStringLiteral("radius.%1: must be a number or object").arg(it.key()));
        }
    }
}

static void validateShadow(const QJsonValue &v, ValidationResult &result)
{
    if (!v.isObject()) return;
    QJsonObject obj = v.toObject();
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (!it.value().isObject()) {
            result.addError(QStringLiteral("shadow.%1: must be an object").arg(it.key()));
            continue;
        }
        QJsonObject sd = it.value().toObject();
        if (sd.contains(QStringLiteral("color")) && !isColorValue(sd.value(QStringLiteral("color"))))
            result.addError(QStringLiteral("shadow.%1.color: invalid color").arg(it.key()));
        if (sd.contains(QStringLiteral("blurRadius")) && sd.value(QStringLiteral("blurRadius")).toDouble() < 0)
            result.addError(QStringLiteral("shadow.%1.blurRadius: must be non-negative").arg(it.key()));
    }
}

static void validateAnimation(const QJsonValue &v, ValidationResult &result)
{
    if (!v.isObject()) return;
    QJsonObject obj = v.toObject();
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (!it.value().isObject()) {
            result.addError(QStringLiteral("animation.%1: must be an object").arg(it.key()));
            continue;
        }
        QJsonObject as = it.value().toObject();
        if (as.contains(QStringLiteral("duration")) && as.value(QStringLiteral("duration")).toDouble() < 0)
            result.addError(QStringLiteral("animation.%1.duration: must be non-negative").arg(it.key()));
        if (as.contains(QStringLiteral("delay")) && as.value(QStringLiteral("delay")).toDouble() < 0)
            result.addError(QStringLiteral("animation.%1.delay: must be non-negative").arg(it.key()));
    }
}

static void validateOpacity(const QJsonValue &v, ValidationResult &result)
{
    if (!v.isObject()) return;
    QJsonObject obj = v.toObject();
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (!it.value().isDouble()) {
            result.addError(QStringLiteral("opacity.%1: must be a number").arg(it.key()));
            continue;
        }
        double val = it.value().toDouble();
        if (!ThemeValidator::isInRange(val, 0, 1))
            result.addError(QStringLiteral("opacity.%1: out of range [0..1]").arg(it.key()));
    }
}

ValidationResult validateThemeJson(const QJsonObject &root)
{
    return ThemeValidator().validate(root);
}

ValidationResult validateThemeFile(const QString &path)
{
    return ThemeValidator().validateFile(path);
}

ThemeValidator::ThemeValidator(const QJsonObject &schema)
    : m_schema(schema) {}

ValidationResult ThemeValidator::validate(const QJsonObject &root) const
{
    ValidationResult result;

    if (root.isEmpty()) {
        result.addError(QStringLiteral("theme object is empty"));
        return result;
    }

    if (root.contains(QStringLiteral("version"))) {
        int ver = root.value(QStringLiteral("version")).toInt();
        if (ver != 1)
            result.addWarning(QStringLiteral("version: expected 1, got %1").arg(ver));
    }

    if (root.contains(QStringLiteral("colorScheme"))) {
        QString cs = root.value(QStringLiteral("colorScheme")).toString();
        static const QSet<QString> validSchemes = {
            QStringLiteral("light"), QStringLiteral("dark"), QStringLiteral("highcontrast")
        };
        if (!validSchemes.contains(cs))
            result.addError(QStringLiteral("colorScheme: must be 'light', 'dark', or 'highcontrast'"));
    }

    if (root.contains(QStringLiteral("accentColor"))) {
        if (!isValidColor(root.value(QStringLiteral("accentColor")).toString()))
            result.addError(QStringLiteral("accentColor: invalid color value"));
    }

    if (root.contains(QStringLiteral("palette"))) {
        if (root.value(QStringLiteral("palette")).isObject())
            validatePalette(root.value(QStringLiteral("palette")).toObject(), result);
        else
            result.addError(QStringLiteral("palette: must be a JSON object"));
    } else {
        result.addError(QStringLiteral("palette: required top-level key missing"));
    }

    if (root.contains(QStringLiteral("typography")))
        validateTypography(root.value(QStringLiteral("typography")), result);

    if (root.contains(QStringLiteral("spacing")))
        validateSpacing(root.value(QStringLiteral("spacing")), result);

    if (root.contains(QStringLiteral("radius")))
        validateRadius(root.value(QStringLiteral("radius")), result);

    if (root.contains(QStringLiteral("shadow")))
        validateShadow(root.value(QStringLiteral("shadow")), result);

    if (root.contains(QStringLiteral("animation")))
        validateAnimation(root.value(QStringLiteral("animation")), result);

    if (root.contains(QStringLiteral("opacity")))
        validateOpacity(root.value(QStringLiteral("opacity")), result);

    static const QSet<QString> knownKeys = {
        QStringLiteral("version"), QStringLiteral("themeName"), QStringLiteral("colorScheme"),
        QStringLiteral("accentColor"), QStringLiteral("palette"), QStringLiteral("typography"),
        QStringLiteral("spacing"), QStringLiteral("radius"), QStringLiteral("shadow"),
        QStringLiteral("animation"), QStringLiteral("elevation"), QStringLiteral("opacity"),
        QStringLiteral("iconTokens")
    };
    for (auto it = root.begin(); it != root.end(); ++it) {
        if (!knownKeys.contains(it.key()))
            result.addWarning(QStringLiteral("unknown top-level key '%1'").arg(it.key()));
    }

    return result;
}

ValidationResult ThemeValidator::validateFile(const QString &path) const
{
    ValidationResult result;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        result.addError(QStringLiteral("cannot open file: %1").arg(path));
        return result;
    }

    QJsonParseError parseErr;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseErr);
    if (parseErr.error != QJsonParseError::NoError) {
        result.addError(QStringLiteral("JSON parse error: %1").arg(parseErr.errorString()));
        return result;
    }

    if (!doc.isObject()) {
        result.addError(QStringLiteral("root must be a JSON object"));
        return result;
    }

    return validate(doc.object());
}

} // namespace Lingmo
