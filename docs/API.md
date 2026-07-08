# Lingmo Theme C++ API Reference

## Namespace: `Lingmo`

All public declarations reside in the `Lingmo` namespace.

---

## Classes

### `Lingmo::Theme` — Design Token Singleton

**Header:** `<LingmoTheme/Theme.h>`

`Theme` is a singleton `QObject` that provides the global design token state.

#### Static Methods

| Method | Returns | Description |
|--------|---------|-------------|
| `instance()` | `Theme *` | Returns the global singleton; creates it if none exists |
| `setInstance(Theme *)` | `void` | Replaces the global singleton (caller owns lifetime) |

#### Properties (Q_PROPERTY)

| Property | Type | Access | Notify Signal |
|----------|------|--------|---------------|
| `accentColor` | `QColor` | read/write | `accentColorChanged` |
| `colorScheme` | `ColorScheme` | read/write | `colorSchemeChanged` |
| `themeName` | `QString` | read/write | `themeNameChanged` |
| `palette` | `ColorPalette` | read/write | `paletteChanged` |
| `typography` | `Typography` | read/write | `typographyChanged` |
| `metrics` | `Metrics` | read/write | `metricsChanged` |

#### Methods

| Method | Returns | Description |
|--------|---------|-------------|
| `accentColor()` | `QColor` | Current accent color |
| `setAccentColor(QColor)` | `void` | Set accent color; triggers signals |
| `colorScheme()` | `ColorScheme` | Current color scheme enum |
| `setColorScheme(ColorScheme)` | `void` | Set scheme; triggers signals |
| `themeName()` | `QString` | Current theme name |
| `setThemeName(QString)` | `void` | Set name; triggers signals |
| `palette()` | `ColorPalette` | Full semantic color palette |
| `setPalette(ColorPalette)` | `void` | Replace palette; triggers signals |
| `typography()` | `Typography` | Full typography definition |
| `setTypography(Typography)` | `void` | Replace typography; triggers signals |
| `metrics()` | `Metrics` | Full metrics definition |
| `setMetrics(Metrics)` | `void` | Replace metrics; triggers signals |
| `cornerRadii(int level = 0)` | `CornerRadii` | Corner radii for a given level |
| `shadow(ElevationLevel)` | `ShadowDefinition` | Shadow definition for an elevation level |
| `animation(QString name)` | `AnimationSpec` | Animation spec by name |
| `loadFromFile(QString path)` | `bool` | Load theme from a JSON file |
| `loadFromDir(QString dirPath)` | `bool` | Load theme by scanning a directory |

#### Signals

| Signal | Emission |
|--------|----------|
| `accentColorChanged()` | After `setAccentColor` |
| `colorSchemeChanged()` | After `setColorScheme` |
| `themeNameChanged()` | After `setThemeName` |
| `paletteChanged()` | After `setPalette` |
| `typographyChanged()` | After `setTypography` |
| `metricsChanged()` | After `setMetrics` |
| `themeChanged()` | After any property change |

---

### `Lingmo::ColorPalette` — Semantic Color Palette

**Header:** `<LingmoTheme/ColorPalette.h>`

Value type (copyable, movable, comparable).

#### Methods

| Method | Returns | Description |
|--------|---------|-------------|
| `background()` / `setBackground(QColor)` | `QColor` | Base background |
| `foreground()` / `setForeground(QColor)` | `QColor` | Base foreground text color |
| `accent()` / `setAccent(QColor)` | `QColor` | Accent/highlight brand color |
| `accentForeground()` / `setAccentForeground(QColor)` | `QColor` | Text on accent backgrounds |
| `surface()` / `setSurface(QColor)` | `QColor` | Surface/panel background |
| `surfaceVariant()` / `setSurfaceVariant(QColor)` | `QColor` | Alternate surface color |
| `border()` / `setBorder(QColor)` | `QColor` | Default border color |
| `borderHover()` / `setBorderHover(QColor)` | `QColor` | Hover state border color |
| `highlight()` / `setHighlight(QColor)` | `QColor` | Selection highlight background |
| `highlightForeground()` / `setHighlightForeground(QColor)` | `QColor` | Text on highlight |
| `success()` / `setSuccess(QColor)` | `QColor` | Success semantic color |
| `warning()` / `setWarning(QColor)` | `QColor` | Warning semantic color |
| `error()` / `setError(QColor)` | `QColor` | Error semantic color |
| `info()` / `setInfo(QColor)` | `QColor` | Informational semantic color |
| `link()` / `setLink(QColor)` | `QColor` | Hyperlink color |

#### Constructors

- `ColorPalette()` — initialized with light-theme defaults
- `ColorPalette(const ColorPalette &)` — copy
- `ColorPalette(ColorPalette &&)` — move
- `~ColorPalette()`

#### Operators

- `operator=(const ColorPalette &)` — copy assign
- `operator=(ColorPalette &&)` — move assign
- `operator==(const ColorPalette &)` — deep equality
- `operator!=(const ColorPalette &)` — inequality

---

### `Lingmo::Typography` — Typography Definition

**Header:** `<LingmoTheme/Typography.h>`

Value type mapping font roles to font definitions.

#### Methods

| Method | Returns | Description |
|--------|---------|-------------|
| `font(FontRole)` | `FontDefinition` | Font definition for a role |
| `setFont(FontRole, FontDefinition)` | `void` | Set font for a role |
| `allFonts()` | `QHash<FontRole, FontDefinition>` | All role→font mappings |
| `setAllFonts(QHash<...>)` | `void` | Replace all font mappings |

#### Constructors / Operators

Same pattern as `ColorPalette` (copy, move, compare).

---

### `Lingmo::FontDefinition` — Single Font Spec

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `family` | `QString` | `"sans-serif"` | Font family name |
| `pointSize` | `qreal` | `14` | Font size in points |
| `weight` | `int` | `QFont::Normal` | Font weight |
| `lineHeight` | `qreal` | `1.4` | Line height multiplier |
| `letterSpacing` | `QChar` | `0` | Letter spacing |

---

### `Lingmo::Metrics` — Spacing / Shadows / Animations

**Header:** `<LingmoTheme/Metrics.h>`

Value type containing spacing levels, corner radii, shadow definitions, and animation specs.

#### Methods

| Method | Returns | Description |
|--------|---------|-------------|
| `spacing(int level)` | `qreal` | Space value for a level (px) |
| `setSpacing(int, qreal)` | `void` | Set spacing for a level |
| `spacingXXSmall()` | `qreal` | Shorthand for `spacing(1)` |
| `spacingXSmall()` | `qreal` | Shorthand for `spacing(2)` |
| `spacingSmall()` | `qreal` | Shorthand for `spacing(3)` |
| `spacingMedium()` | `qreal` | Shorthand for `spacing(4)` |
| `spacingLarge()` | `qreal` | Shorthand for `spacing(5)` |
| `spacingXLarge()` | `qreal` | Shorthand for `spacing(6)` |
| `spacingXXLarge()` | `qreal` | Shorthand for `spacing(7)` |
| `cornerRadii(int level)` | `CornerRadii` | Corner radii for level |
| `setCornerRadii(int, CornerRadii)` | `void` | Set corner radii for level |
| `shadow(ElevationLevel)` | `ShadowDefinition` | Shadow for elevation level |
| `setShadow(ElevationLevel, ShadowDefinition)` | `void` | Set shadow for elevation level |
| `animation(QString name)` | `AnimationSpec` | Animation by name |
| `setAnimation(QString, AnimationSpec)` | `void` | Set animation by name |

---

### `Lingmo::CornerRadii` — Corner Radii

| Field | Type | Description |
|-------|------|-------------|
| `topLeft` | `qreal` | Top-left corner radius |
| `topRight` | `qreal` | Top-right corner radius |
| `bottomRight` | `qreal` | Bottom-right corner radius |
| `bottomLeft` | `qreal` | Bottom-left corner radius |

Constructors: default, `CornerRadii(qreal uniform)`, `CornerRadii(tl, tr, br, bl)`.

---

### `Lingmo::ShadowDefinition` — Box Shadow

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `color` | `QColor` | `black` | Shadow color |
| `blurRadius` | `qreal` | `0` | Gaussian blur radius |
| `offsetX` | `qreal` | `0` | Horizontal offset |
| `offsetY` | `qreal` | `0` | Vertical offset |
| `spread` | `qreal` | `0` | Spread radius |

---

### `Lingmo::AnimationSpec` — Animation Spec

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `duration` | `qreal` | `200` | Duration in ms |
| `easing` | `QString` | `"easeInOutQuad"` | Easing curve name |
| `delay` | `qreal` | `0` | Delay in ms |

---

## Enumerations

### `Lingmo::ColorScheme`

| Value | Description |
|-------|-------------|
| `Light` | Light/default color scheme |
| `Dark` | Dark color scheme |
| `HighContrast` | High-contrast accessibility scheme |

### `Lingmo::FontRole`

| Value | Description |
|-------|-------------|
| `Body` | Body text |
| `Heading` | Section headings |
| `Caption` | Small caption/annotation text |
| `Monospace` | Code/monospaced text |
| `UI` | UI element labels |
| `Display` | Large display/banner text |

### `Lingmo::ElevationLevel`

| Value | Description |
|-------|-------------|
| `Level0`–`Level6` | Incremental elevation steps |
| `Level8`, `Level12` | Medium elevation |
| `Level16`, `Level24` | High elevation (modal, popup) |

---

## Version Macros

**Header:** `<LingmoTheme/LingmoThemeVersion.h>`

| Macro | Type | Description |
|-------|------|-------------|
| `LINGMOTHEME_VERSION_MAJOR` | `int` | Major version |
| `LINGMOTHEME_VERSION_MINOR` | `int` | Minor version |
| `LINGMOTHEME_VERSION_PATCH` | `int` | Patch version |
| `LINGMOTHEME_VERSION_STR` | `const char *` | Full version string |

---

## Export Macro

**Header:** `<LingmoTheme/LingmoThemeExport.h>`

| Macro | Description |
|-------|-------------|
| `LINGMOTHEME_EXPORT` | DLL export/import for shared library |

---

## JSON Theme Format

The `loadFromFile()` method accepts a JSON object with these top-level keys:

| Key | Type | Required | Description |
|-----|------|----------|-------------|
| `accentColor` | string (#RRGGBB) | No | Brand accent color |
| `colorScheme` | "light" / "dark" / "highcontrast" | No | Color scheme mode |
| `themeName` | string | No | Human-readable theme name |
| `palette` | object | No | Color palette (see below) |
| `typography` | object | No | Typography settings |
| `spacing` | object | No | Spacing values by level |
| `radius` | object | No | Corner radii by level |
| `shadow` | object | No | Shadow definitions by elevation |
| `animation` | object | No | Animation specs by name |
| `opacity` | object | No | Opacity tokens |
| `iconTokens` | object | No | Icon theme overrides |

### Palette Object Keys

Each value is a hex color string (`#RRGGBB` or `#AARRGGBB`) or an RGB array `[r, g, b]`:

`background`, `foreground`, `accent`, `accentForeground`, `surface`, `surfaceVariant`, `border`, `borderHover`, `highlight`, `highlightForeground`, `success`, `warning`, `error`, `info`, `link`

### Typography Object

```json
{
  "typography": {
    "body": { "family": "...", "pointSize": 14, "weight": 400, "lineHeight": 1.5 },
    "heading": { ... },
    "caption": { ... },
    "monospace": { ... },
    "ui": { ... },
    "display": { ... }
  }
}
```

Role keys match `FontRole` enum names (lowercase).
