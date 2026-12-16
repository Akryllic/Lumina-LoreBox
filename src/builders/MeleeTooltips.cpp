#include "PCH.h"
#include "TooltipBuilder.h"

#include <array>
#include <format>
#include <string>
#include <string_view>

#include "Forms.h"
#include "Translator.h"

namespace
{
    constexpr std::array<std::string_view, 5> kRoman{ "I", "II", "III", "IV", "V" };

    // Exact PoE 2.0.0.0 Iron..Daedric rank tables from PerkBleedingTier*, Bladesman30/DeepWounds30, and PerkDefenseDebuffTier*.
    struct BleedRange
    {
        std::string_view dps;
        int dur;
    };
    constexpr std::array<BleedRange, 5> kBleedByRank{ {
        { "1.0 to 3.8", 3 },
        { "1.3 to 4.1", 4 },
        { "1.5 to 4.4", 5 },
        { "1.9 to 4.7", 6 },
        { "2.2 to 5.0", 7 },
    } };

    struct PiercingRange
    {
        int minChance;
        int maxChance;
        int minDmgPct;
        int maxDmgPct;
    };
    constexpr std::array<PiercingRange, 5> kPiercingByRank{ {
        { 3, 10, 15, 36 },
        { 5, 12, 20, 41 },
        { 7, 14, 25, 46 },
        { 9, 16, 30, 51 },
        { 11, 18, 35, 56 },
    } };

    struct CrushingRange
    {
        int minShred;
        int maxShred;
    };
    constexpr std::array<CrushingRange, 5> kCrushingByRank{ {
        { 4, 11 },
        { 5, 12 },
        { 6, 13 },
        { 7, 14 },
        { 8, 15 },
    } };
}

namespace TooltipBuilder
{
    void RefreshAll()
    {
        const auto st = Snapshot::Capture();
        const bool hasCalibrePoE = Forms::Get().hasCalibrePoE;
        RefreshMelee(st, hasCalibrePoE);
        RefreshArcheryAndAmmo(st, hasCalibrePoE);
        RefreshArmorAndGear(st, hasCalibrePoE);
        RefreshArcaneAndSynergy(st);
    }

    void RefreshMelee(const Snapshot::PlayerState& a_st, bool a_hasCalibrePoE)
    {
        // One-Handed Bladed (ranks 1..5)
        for (std::size_t i = 0; i < 5; ++i) {
            const auto& r = kBleedByRank[i];
            const int effDur = r.dur + (a_st.hackAndSlash90 ? 1 : 0);
            const std::string header = std::format("One-Handed · Bladed {}", kRoman[i]);
            const std::string core = std::format("Bleed: {} dmg/s for {}s (scales by material)", r.dps, effDur);

            std::string active;
            std::string guide;
            if (a_st.hackAndSlash30) {
                AppendSep(active, "Bloodletter");
            } else {
                AppendSep(guide, "Bloodletter (bleed)");
            }
            if (a_st.hackAndSlash60) {
                AppendSep(active, "A Thousand Cuts (stacks)");
            } else {
                AppendSep(guide, "A Thousand Cuts");
            }
            if (a_st.hackAndSlash90) {
                AppendSep(active, "Bleed Out (+1s, 5-wound burst)");
            } else {
                AppendSep(guide, "Bleed Out");
            }
            if (a_st.classReaver) {
                AppendSep(active, "Reaver (+25% vs bleeding)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_1H_Bladed{}", i + 1),
                FormatBlock(kColorBladed, header, core, active, guideLine));
        }

        // One-Handed Piercing (ranks 1..5)
        for (std::size_t i = 0; i < 5; ++i) {
            const auto& r = kPiercingByRank[i];
            const std::string header = std::format("One-Handed · Piercing {}", kRoman[i]);
            const std::string core = std::format(
                "Crit: +{} to {}% chance, +{} to {}% crit dmg (by material)",
                r.minChance,
                r.maxChance,
                r.minDmgPct,
                r.maxDmgPct);

            std::string active;
            std::string guide;
            if (a_st.bladesman30) {
                AppendSep(active, "Piercing Fangs");
            } else {
                AppendSep(guide, "Piercing Fangs (crit)");
            }
            if (a_st.bladesman60) {
                AppendSep(active, "Backstab (+5% / +15% behind, +50% crit dmg)");
            } else {
                AppendSep(guide, "Backstab");
            }
            if (a_st.bladesman90) {
                AppendSep(active, "Shrike (35% / 75% armor bypass)");
            } else {
                AppendSep(guide, "Shrike");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_1H_Piercing{}", i + 1),
                FormatBlock(kColorPiercing, header, core, active, guideLine));
        }

        // One-Handed Crushing (ranks 1..5)
        for (std::size_t i = 0; i < 5; ++i) {
            const auto& r = kCrushingByRank[i];
            const std::string header = std::format("One-Handed · Crushing {}", kRoman[i]);
            const std::string core = std::format("Armor Shred: -{} to {} AR for 6s (by material)", r.minShred, r.maxShred);

            std::string active;
            std::string guide;
            if (a_st.boneBreaker30) {
                AppendSep(active, "Bone Breaker");
            } else {
                AppendSep(guide, "Bone Breaker (shred)");
            }
            if (a_st.boneBreaker60) {
                AppendSep(active, "Blackjack (PA slows move 20%, atk 10%)");
            } else {
                AppendSep(guide, "Blackjack");
            }
            if (a_st.boneBreaker90) {
                AppendSep(active, "Bell-Ringer (PA stun, -50% dmg & silence 6s)");
            } else {
                AppendSep(guide, "Bell-Ringer");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_1H_Crushing{}", i + 1),
                FormatBlock(kColorCrushing, header, core, active, guideLine));
        }

        // Two-Handed Bladed (ranks 1..5)
        for (std::size_t i = 0; i < 5; ++i) {
            const auto& r = kBleedByRank[i];
            const int effDur = r.dur * (a_st.limbsplitter90 ? 2 : 1);
            const std::string header = std::format("Two-Handed · Bladed {}", kRoman[i]);
            const std::string core = std::format("Bleed: {} dmg/s for {}s (scales by material)", r.dps, effDur);

            std::string active;
            std::string guide;
            if (a_st.limbsplitter30) {
                AppendSep(active, "Lacerate");
            } else {
                AppendSep(guide, "Lacerate (bleed)");
            }
            if (a_st.limbsplitter60) {
                AppendSep(active, "Blood from a Stone (undead/machines)");
            } else {
                AppendSep(guide, "Blood from a Stone");
            }
            if (a_st.limbsplitter90) {
                AppendSep(active, "Mortal Wounds (2x dur, execute <15% HP)");
            } else {
                AppendSep(guide, "Mortal Wounds");
            }
            if (a_st.classReaver) {
                AppendSep(active, "Reaver (+25% vs bleeding)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_2H_Bladed{}", i + 1),
                FormatBlock(kColorBladed, header, core, active, guideLine));
        }

        // Two-Handed Piercing (ranks 1..5)
        for (std::size_t i = 0; i < 5; ++i) {
            const auto& r = kPiercingByRank[i];
            const std::string header = std::format("Two-Handed · Piercing {}", kRoman[i]);
            const std::string core = std::format(
                "Crit: +{} to {}% chance, +{} to {}% crit dmg (by material)",
                r.minChance,
                r.maxChance,
                r.minDmgPct,
                r.maxDmgPct);

            std::string active;
            std::string guide;
            if (a_st.deepWounds30) {
                AppendSep(active, "Impale");
            } else {
                AppendSep(guide, "Impale (crit)");
            }
            if (a_st.deepWounds60) {
                AppendSep(active, "Heart-Seeker (50% AP / pure vs unarmored)");
            } else {
                AppendSep(guide, "Heart-Seeker");
            }
            const std::string apexCap = a_hasCalibrePoE ? "+15% crit, +60% crit dmg" : "+15% crit, +200% crit dmg";
            if (a_st.apexHunter) {
                AppendSep(active, std::format("Apex Hunter (up to {})", apexCap));
            } else {
                AppendSep(guide, "Apex Hunter");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_2H_Piercing{}", i + 1),
                FormatBlock(kColorPiercing, header, core, active, guideLine));
        }

        // Two-Handed Crushing (ranks 1..5)
        for (std::size_t i = 0; i < 5; ++i) {
            const auto& r = kCrushingByRank[i];
            const int mult = a_st.skullcrusher90 ? 2 : 1;
            const std::string header = std::format("Two-Handed · Crushing {}", kRoman[i]);
            const std::string core = std::format(
                "Armor Shred: -{} to {} AR for 6s (by material)",
                r.minShred * mult,
                r.maxShred * mult);

            std::string active;
            std::string guide;
            if (a_st.skullcrusher30) {
                AppendSep(active, "Crushing Blows");
            } else {
                AppendSep(guide, "Crushing Blows (shred)");
            }
            if (a_st.skullcrusher60) {
                AppendSep(active, "Falling Mountain (stagger, weight PA)");
            } else {
                AppendSep(guide, "Falling Mountain");
            }
            if (a_st.skullcrusher90) {
                AppendSep(active, "Ruination (2x shred, shatter shields)");
            } else {
                AppendSep(guide, "Ruination");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_2H_Crushing{}", i + 1),
                FormatBlock(kColorCrushing, header, core, active, guideLine));
        }

        // Maces and Warhammers lock-smashing perk
        if (a_st.forceIt) {
            Translator::SetEntry(
                "$LoreBox_Lumina_Weap_ForceIt",
                FormatBlock(kColorCrushing, "Lockbreaker", "Strikes can smash open locked chests and doors.", "Force It", ""));
        } else {
            Translator::SetEntry(
                "$LoreBox_Lumina_Weap_ForceIt",
                FormatBlock(kColorCrushing, "Lockbreaker", "Can smash locked chests and doors.", "", "Perk: Force It (Lockpicking)"));
        }

        // Duelist trait synergy on 1H weapons (shown only when owned)
        if (a_st.traitDuelist) {
            Translator::SetEntry(
                "$LoreBox_Lumina_1H_Duelist",
                FormatBlock(
                    kColorActive,
                    "Trait · Duelist",
                    "+12% damage and +8% crit with an empty off hand (-12% with a shield or off-hand).",
                    "",
                    ""));
        } else {
            Translator::EraseEntry("$LoreBox_Lumina_1H_Duelist");
        }
    }
}
