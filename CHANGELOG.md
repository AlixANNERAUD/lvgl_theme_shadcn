# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [0.5.3](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.5.2...v0.5.3) - 2026-12-24

### Fixed

- darken the text of destructive buttons in light palettes ([#31](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/31))

## [0.5.2](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.5.1...v0.5.2) - 2026-12-23

### Added

- apply the classic Vega style to controls and dialogs ([#29](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/29))

### Fixed

- keep slider knobs and input values visible at each density ([#28](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/28))

## [0.5.1](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.5.0...v0.5.1) - 2026-12-02

### Added

- make the message box close button a small muted icon button ([#23](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/23))

### Fixed

- stop logging a warning for each size style that an object does not have ([#21](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/21))
- add line spacing to message box text and card descriptions ([#22](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/22))

## [0.5.0](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.4.0...v0.5.0) - 2026-11-19

### Added

- show checked outline and ghost buttons as toggles ([#14](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/14))
- add a radio role for checkboxes ([#15](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/15))

## [0.4.0](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.3.1...v0.4.0) - 2026-11-19

### Added

- add a transparent surface for layout containers ([#11](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/11))
- [**breaking**] add a medium font slot ([#13](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/13))

### Fixed

- space dropdown options and show pressed outline and ghost buttons on muted surfaces ([#12](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/pull/12))

### Breaking

- `lv_theme_shadcn_fonts_t` gains a `medium` font at the end of the struct, used by button labels, the checked tab button and the card title role once it differs from `normal`. Code compiled against the previous header passes a smaller struct: rebuild it. Positional initialisers still compile but warn under `-Wmissing-field-initializers`; use designated initialisers (`.small`, `.normal`, ..., `.medium`). In Rust, `Fonts` has the new `medium` field.

## [0.3.1](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.3.0...v0.3.1) - 2026-10-15

### Miscellaneous

- pass arduino-lint for the library manager

## [0.3.0](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.2.0...v0.3.0) - 2026-10-15

### Breaking

- `lv_theme_shadcn_fonts_t` gains `h1`, `h2` and `h3` heading fonts at the end of the struct. Positional initialisers with four fields still compile but warn under `-Wmissing-field-initializers`; use designated initialisers (`.small`, `.normal`, `.large`, `.mono`, `.h1`, ...). In Rust, `Fonts` has the new `h1`, `h2` and `h3` fields.
- Plain containers (cards) now use shadcn's larger card radius.

### Added

- add shadcn radius setting
- add button sizes
- add hover feedback for pointer devices
- add shadcn text roles
- add badge, alert, separator, skeleton and card roles
- expose radius and sizes in the rust crate
- expose text and component roles in the rust crate
- import any shadcn theme css into a palette
- reduced motion flag to disable the skeleton pulse
- pick radius in the gallery
- use text and component roles in the demo scenes, with a new display scene

### Documentation

- document radius, sizes, roles, typography and theme import

## [0.2.0](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.1.1...v0.2.0) - 2026-10-15

### Added

- add every shadcn base and accent palette
- expose shadcn palettes in the rust crate
- switch base and accent live in the gallery

### Fixed

- style lines so scale needles are visible

### Documentation

- show every palette in the readme
- list lines and unstyled media widgets

## [0.1.1](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/compare/v0.1.0...v0.1.1) - 2026-10-14

### Fixed

- publish to the alix-anneraud platformio account
- keep list rows inside rounded corners
- pad tab bar evenly around the active tab
- keep the focus ring visible in the buttons demo

### Miscellaneous

- make the repository root the sys crate package

## [0.1.0](https://github.com/AlixANNERAUD/lvgl_theme_shadcn/releases/tag/v0.1.0) - 2026-10-14

### Added

- add lvgl_theme_shadcn_sys crate
- add safe lvgl_theme_shadcn crate

### Changed

- return option from theme palette and rename with_primary

### Miscellaneous

- release crates with release-plz
