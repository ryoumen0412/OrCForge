pragma Singleton
import QtQuick

/**
 * @doc Theme.qml
 * @brief Centralized Design System Singleton for OrCForge UI.
 *
 * Defines the Obsidian & Gold Arcana design language: deep dark surfaces,
 * warm gold accents, glassmorphic translucencies, glow effects, typography scale,
 * and spacing primitives for a premium dark-fantasy desktop experience.
 */
Item {
    // ── Surface & Background Colors ──────────────────────────────────────
    readonly property color background: "#0D0C0B"                              ///< Deep obsidian app background.
    readonly property color surfaceDark: "#171513"                             ///< Elevated container surface.
    readonly property color gridContainerBg: Qt.rgba(0.08, 0.07, 0.06, 0.80)  ///< Glassmorphic dark container.
    readonly property color cardBackground: Qt.rgba(0.14, 0.12, 0.10, 0.72)   ///< Glass card surface.
    readonly property color cardBackgroundHover: Qt.rgba(0.18, 0.16, 0.13, 0.82) ///< Elevated card hover surface.
    readonly property color cardBackgroundSolid: "#1E1A17"                     ///< Opaque modals/footers/dialogs.

    // ── Typography Colors ────────────────────────────────────────────────
    readonly property color textPrimary: "#F5F0EB"           ///< Primary high-contrast text.
    readonly property color textSecondary: "#A89E94"          ///< Muted secondary/label text.
    readonly property color textAccent: "#F0C048"             ///< Warm gold accent text.
    readonly property color textDim: "#6B6058"                ///< Dim tertiary text.

    // ── Accent & Brand Colors ────────────────────────────────────────────
    readonly property color accentPrimary: "#F0C048"          ///< Warm gold primary accent.
    readonly property color accentGold: "#F0C048"             ///< Gold accent alias.
    readonly property color accentSecondary: "#C99A2E"        ///< Muted gold secondary accent.
    readonly property color accentGlow: Qt.rgba(0.94, 0.75, 0.28, 0.20) ///< Amber glow tint for hover/focus.

    // ── Button Colors ────────────────────────────────────────────────────
    readonly property color buttonPrimary: "#241E1A"          ///< Default dark button bg.
    readonly property color buttonHover: "#342C26"            ///< Subtle hover elevation.
    readonly property color buttonCta: "#2C2418"              ///< CTA button bg (pairs with gold border).
    readonly property color buttonCtaHover: "#3D3220"         ///< CTA hover state.

    // ── Border & Separator Colors ────────────────────────────────────────
    readonly property color borderDark: "#2A2420"             ///< Subtle container border.
    readonly property color borderMedium: "#3E352E"           ///< Medium border for cards.
    readonly property color borderLight: "#5C5046"            ///< Active/focused border.
    readonly property color borderGold: "#D4AF37"             ///< Gold highlight border.

    // ── Feedback Colors ──────────────────────────────────────────────────
    readonly property color danger: "#E5534B"                 ///< Soft red error/destructive.
    readonly property color dangerHover: "#F87171"            ///< Brighter danger on hover.
    readonly property color success: "#3FB950"                ///< Green success.
    readonly property color warning: "#D29922"                ///< Amber warning.

    // ── Font Families ────────────────────────────────────────────────────
    readonly property string titleFontFamily: "Cinzel, Georgia, serif"
    readonly property string bodyFontFamily: "Inter, Segoe UI, sans-serif"

    // ── Typography Scale (pixel sizes) ───────────────────────────────────
    readonly property int fontHero: 48        ///< Hero / splash titles.
    readonly property int fontH1: 24          ///< Page headers.
    readonly property int fontH2: 18          ///< Section headers.
    readonly property int fontH3: 15          ///< Card titles.
    readonly property int fontBody: 13        ///< Body text.
    readonly property int fontCaption: 11     ///< Captions, labels, metadata.
    readonly property int fontMicro: 9        ///< Stat labels, tiny badges.

    // ── Spacing & Radius ─────────────────────────────────────────────────
    readonly property int radiusSmall: 4      ///< Buttons, pills.
    readonly property int radiusMedium: 8     ///< Cards, containers.
    readonly property int radiusLarge: 12     ///< Modals, dialogs.
    readonly property int radiusRound: 999    ///< Fully round (avatar rings).

    readonly property int spacingTiny: 4
    readonly property int spacingSmall: 8
    readonly property int spacingMedium: 12
    readonly property int spacingBase: 16
    readonly property int spacingLarge: 24
    readonly property int spacingXL: 32
}
