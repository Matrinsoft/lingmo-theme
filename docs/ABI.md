# ABI Stability Guide

## SONAME

Current: `libLingmoTheme.so.1`

Target: `libLingmoTheme.so.1` — frozen for the v1 release line.

## ABI Commitments

The following are guaranteed to remain ABI-stable within the same SONAME:

- `Lingmo::Theme` class layout and virtual table (no new virtual methods)
- All public methods listed in API.md
- Size and alignment of all value types (`ColorPalette`, `Typography`, `Metrics`, `CornerRadii`, `ShadowDefinition`, `AnimationSpec`, `FontDefinition`)
- Enum values (`ColorScheme`, `FontRole`, `ElevationLevel`)
- Signal signatures

## ABI-Unstable (may change at any time)

- Private implementation classes (`*Private`, `*_p.h`)
- Internal detail headers (`detail/*`)
- The `ThemeManagerPrivate` singleton internals
- Order of member variables in private classes

## Changing ABI

If an ABI break is required (e.g., new virtual method, changed enum values, changed struct layout):

1. Bump the SONAME: `libLingmoTheme.so.2`
2. Update the `SOVERSION` in `src/LingmoTheme/CMakeLists.txt`
3. Update all downstream packages (`lingmo-style`, `lingmo-controls`, `lingmo-shell`) to link the new SO
4. Coordinate the release across all repositories
5. Document changes in `CHANGELOG.md`

## Checking ABI

Use the `abi.yml` workflow to compare built libraries:

```bash
abi-compliance-checker -lib LingmoTheme -old libLingmoTheme.so.1.old -new libLingmoTheme.so.1.new
abi-dumper libLingmoTheme.so.1 -o ABI.dump
abi-tracker -build ABI.dump
```

## Breaking Changes Checklist

Before merging any public header change, verify:

- [ ] No new virtual methods added to `Theme`
- [ ] No new pure virtual methods
- [ ] No member variables added to public structs (`CornerRadii`, `ShadowDefinition`, `AnimationSpec`, `FontDefinition`)
- [ ] No enum values reordered or removed
- [ ] No `Q_PROPERTY` removed (adding is safe)
- [ ] No signal signatures changed
- [ ] SONAME bumped if any of the above were unavoidable
