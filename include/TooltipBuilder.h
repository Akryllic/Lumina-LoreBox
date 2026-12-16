#pragma once

#include <string>
#include <string_view>

#include "PlayerSnapshot.h"

namespace TooltipBuilder
{
    inline constexpr std::string_view kColorActive = "#7FC98A";
    inline constexpr std::string_view kColorWarn = "#E06C75";
    inline constexpr std::string_view kColorGuide = "#9AA5B1";
    inline constexpr std::string_view kColorBladed = "#E06C75";
    inline constexpr std::string_view kColorPiercing = "#5BB8CC";
    inline constexpr std::string_view kColorCrushing = "#C97A5B";
    inline constexpr std::string_view kColorShortbow = "#7FC98A";
    inline constexpr std::string_view kColorLongbow = "#6FAEE0";
    inline constexpr std::string_view kColorCrossbow = "#C97A5B";
    inline constexpr std::string_view kColorHeavy = "#78B7C5";
    inline constexpr std::string_view kColorLight = "#8FBF8F";
    inline constexpr std::string_view kColorSilver = "#CBD5E1";
    inline constexpr std::string_view kColorArcane = "#7E9ED6";
    inline constexpr std::string_view kColorCopper = "#C96F4A";

    // Wraps text in a Scaleform HTML font colour tag.
    [[nodiscard]] inline std::string Color(std::string_view a_hex, std::string_view a_text)
    {
        std::string out;
        out.reserve(a_hex.size() + a_text.size() + 24);
        out.append("<font color=\"");
        out.append(a_hex);
        out.append("\">");
        out.append(a_text);
        out.append("</font>");
        return out;
    }

    // Joins a non-empty list of items with ", ".
    inline void AppendSep(std::string& a_dst, std::string_view a_item)
    {
        if (!a_dst.empty()) {
            a_dst.append(", ");
        }
        a_dst.append(a_item);
    }

    // Formats a compact block with coloured header, optional core line, active perk line, and muted guide line.
    [[nodiscard]] inline std::string FormatBlock(
        std::string_view a_headerColor,
        std::string_view a_header,
        std::string_view a_coreLine,
        std::string_view a_activeLine,
        std::string_view a_guideLine)
    {
        std::string out = Color(a_headerColor, a_header);
        if (!a_coreLine.empty()) {
            out.append("<br>");
            out.append(a_coreLine);
        }
        if (!a_activeLine.empty()) {
            out.append("<br>");
            out.append(Color(kColorActive, "Active: "));
            out.append(a_activeLine);
        }
        if (!a_guideLine.empty()) {
            out.append("<br>");
            out.append(Color(kColorGuide, a_guideLine));
        }
        return out;
    }

    // Rebuilds all dynamic LoreBox translations from the current player snapshot on the main thread.
    void RefreshAll();

    // Domain refreshers called by RefreshAll.
    void RefreshMelee(const Snapshot::PlayerState& a_st, bool a_hasCalibrePoE);
    void RefreshArcheryAndAmmo(const Snapshot::PlayerState& a_st, bool a_hasCalibrePoE);
    void RefreshArmorAndGear(const Snapshot::PlayerState& a_st, bool a_hasCalibrePoE);
    void RefreshArcaneAndSynergy(const Snapshot::PlayerState& a_st);
}
