#include "PCH.h"
#include "TooltipBuilder.h"

#include <algorithm>
#include <array>
#include <format>
#include <string>
#include <string_view>

#include "Translator.h"

namespace
{
    struct LithoGem
    {
        std::string_view keySuffix;
        std::string_view colorHex;
        std::string_view gemName;
        std::string_view schools;
    };

    // Exact PoE 2.0.0.0 alignments from BOOK PoE_BOOK_ENCH_LithomancyGuide (0x06000A63).
    constexpr std::array<LithoGem, 6> kLithoGems{ {
        { "Diamond", "#E2E8F0", "Diamond", "All enchantments" },
        { "Ruby", "#E06C75", "Ruby", "Health, Resist Fire, Warrior skills, Destruction, Light Armor" },
        { "Sapphire", "#6FAEE0", "Sapphire", "Magicka, Resist Frost, Mage skills, Block, Sneak" },
        { "Emerald", "#7FC98A", "Emerald", "Stamina, Resist Poison, Stealth skills, Archery, Alteration" },
        { "Amethyst", "#B86B8E", "Amethyst / Moonstone", "Resist Shock, Conjuration, Illusion, Alchemy, Sneak, Lockpicking, One-Handed" },
        { "Garnet", "#C96F4A", "Garnet / Onyx", "Resist Disease, Restoration, Two-Handed, Heavy Armor, Smithing, Pickpocket" },
    } };

    struct StaffSchool
    {
        std::string_view keySuffix;
        std::string_view schoolName;
        int Snapshot::PlayerState::* skillPtr;
    };

    constexpr std::array<StaffSchool, 5> kStaffSchools{ {
        { "Alt", "Alteration", &Snapshot::PlayerState::skillAlteration },
        { "Con", "Conjuration", &Snapshot::PlayerState::skillConjuration },
        { "Des", "Destruction", &Snapshot::PlayerState::skillDestruction },
        { "Ill", "Illusion", &Snapshot::PlayerState::skillIllusion },
        { "Res", "Restoration", &Snapshot::PlayerState::skillRestoration },
    } };
}

namespace TooltipBuilder
{
    void RefreshArcaneAndSynergy(const Snapshot::PlayerState& a_st)
    {
        // Lithomancy gem-aligned jewelry (Inventory + Enchanting UX)
        for (const auto& gem : kLithoGems) {
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_Litho_{}", gem.keySuffix),
                FormatBlock(
                    gem.colorHex,
                    std::format("Lithomancy · {}", gem.gemName),
                    std::format("+15% enchanting power: {}.", gem.schools),
                    a_st.lithomancy ? "Lithomancy" : "",
                    a_st.lithomancy ? "" : "Perk: Lithomancy (Enchanting)"));
        }

        // Mystic Weave & Tailor on clothing and robes
        {
            std::string active;
            std::string guide;
            if (a_st.mysticWeave) {
                AppendSep(active, "Mystic Weave (+20% enchantment power)");
            } else {
                AppendSep(guide, "Mystic Weave (+20% ench)");
            }
            if (a_st.tailor) {
                AppendSep(active, "Tailor (Quality workbench upgrade: +20% ench, higher value)");
            } else {
                AppendSep(guide, "Tailor (+20% Quality ench)");
            }
            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Clothing_Mystic",
                FormatBlock(kColorHeavy, "Clothing & Robes", "Eligible for Mystic Weave and Quality tailoring.", active, guideLine));
        }

        // Staves & Staff Channeling
        for (const auto& sc : kStaffSchools) {
            const int schoolSkill = a_st.*(sc.skillPtr);
            const int cap = a_st.staffChannelingRank >= 2 ? 100 : 75;
            const int avgSkill = std::clamp((a_st.skillEnchanting + schoolSkill) / 2, 0, 100);
            const int estBonus = (cap * avgSkill) / 100;

            std::string active;
            std::string guide;
            if (a_st.staffChannelingRank >= 2) {
                active = std::format("Staff Channeling II (+{}% est. power, fast recharge)", estBonus);
            } else if (a_st.staffChannelingRank == 1) {
                active = std::format("Staff Channeling I (+{}% est. power, steady recharge)", estBonus);
            } else {
                guide = "Perks: Staff Channeling I/II (up to +75% / +100% power & recharge)";
            }

            Translator::SetEntry(
                std::format("$LoreBox_Lumina_Staff_{}", sc.keySuffix),
                FormatBlock(
                    kColorLongbow,
                    std::format("Staff · {}", sc.schoolName),
                    std::format("Scales with Enchanting ({}) and {} ({}).", a_st.skillEnchanting, sc.schoolName, schoolSkill),
                    active,
                    guide));
        }
        {
            std::string active;
            std::string guide;
            if (a_st.staffChannelingRank >= 2) {
                active = "Staff Channeling II (up to +100% power, fast recharge)";
            } else if (a_st.staffChannelingRank == 1) {
                active = "Staff Channeling I (up to +75% power, steady recharge)";
            } else {
                guide = "Perks: Staff Channeling I/II (up to +75% / +100% power & recharge)";
            }
            Translator::SetEntry(
                "$LoreBox_Lumina_Staff_Generic",
                FormatBlock(kColorLongbow, "Arcane Staff", "Scales with Enchanting and its spell school.", active, guide));
        }

        // Masterwork & Quality status badges
        Translator::SetEntry(
            "$LoreBox_Lumina_Masterwork",
            FormatBlock(
                kColorCopper,
                "Dragonblood Masterwork",
                "+50% tempered strength and +25% enchantment power.",
                a_st.dragonbloodMasterwork ? "Dragonblood Masterwork" : "",
                ""));
        Translator::SetEntry(
            "$LoreBox_Lumina_Quality",
            FormatBlock(
                kColorHeavy,
                "Quality Tailoring",
                "+20% enchantment power and increased sell value.",
                a_st.tailor ? "Tailor" : "",
                ""));

        // Silver weapons (PoE undead + Apprentice Smithing + Witcher class)
        {
            std::string active;
            std::string guide;
            if (a_st.apprenticeSmithing) {
                AppendSep(active, "Apprentice Smithing (2x tempering)");
            } else {
                AppendSep(guide, "Apprentice Smithing (2x tempering)");
            }
            if (a_st.classWitcher) {
                AppendSep(active, "Witcher (+20% Silver weapon damage)");
            }
            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perk: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Silver_Weap",
                FormatBlock(kColorSilver, "Silver Weapon", "Deals +20 bonus damage against undead and werewolves.", active, guideLine));
        }

        // Bound weapons (Conjuration perks + Soulbound trait)
        {
            std::string active;
            std::string guide;
            if (a_st.mysticBinding) {
                AppendSep(active, "Mystic Binding (+damage)");
            } else {
                AppendSep(guide, "Mystic Binding");
            }
            if (a_st.soulStealer) {
                AppendSep(active, "Soul Stealer (Soul Trap)");
            } else {
                AppendSep(guide, "Soul Stealer");
            }
            if (a_st.oblivionBinding) {
                AppendSep(active, "Oblivion Binding (banish/turn)");
            }
            if (a_st.arcaneStrike) {
                AppendSep(active, "Arcane Strike (PA wave)");
            }
            if (a_st.thirstyBlade) {
                AppendSep(active, "Thirsty Blade (absorb 10 HMS)");
            }
            if (a_st.traitSoulbound) {
                AppendSep(active, "Soulbound (+12% damage, +50% duration)");
            }
            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Bound_Weap",
                FormatBlock(kColorArcane, "Bound Weapon", "Conjured armament scaled by Conjuration perks.", active, guideLine));
        }

        // Divines Amulet (Aedric Respite trait)
        Translator::SetEntry(
            "$LoreBox_Lumina_Divines_Amulet",
            FormatBlock(
                kColorSilver,
                "Amulet of the Divines",
                "Aedric Respite grants +15% Restoration and +1 momentum on spell blocks.",
                a_st.traitAedricRespite ? "Aedric Respite" : "",
                a_st.traitAedricRespite ? "" : "Synergy: Aedric Respite (Lumina Trait)"));

        // Trait-only conditional keys (erased when the player does not have the trait so non-matching characters see zero clutter)
        if (a_st.traitDwemercraft) {
            Translator::SetEntry(
                "$LoreBox_Lumina_Dwemer_Weap",
                FormatBlock(kColorActive, "Trait · Dwemercraft", "+15% Dwarven weapon damage and -25% weight.", "", ""));
            Translator::SetEntry(
                "$LoreBox_Lumina_Dwemer_Armor",
                FormatBlock(
                    kColorActive,
                    "Trait · Dwemercraft",
                    "+15% Dwarven Armor Rating and -25% weight (+15% Shock & Blunt damage taken while worn).",
                    "",
                    ""));
        } else {
            Translator::EraseEntry("$LoreBox_Lumina_Dwemer_Weap");
            Translator::EraseEntry("$LoreBox_Lumina_Dwemer_Armor");
        }

        if (a_st.traitAedricRespite) {
            Translator::SetEntry(
                "$LoreBox_Lumina_Daedric_Gear",
                FormatBlock(
                    kColorWarn,
                    "Trait · Aedric Respite",
                    "Carrying Daedric gear drains 2 Health/s (down to 1 Health out of combat).",
                    "",
                    ""));
        } else {
            Translator::EraseEntry("$LoreBox_Lumina_Daedric_Gear");
        }

        if (a_st.traitSoulbound) {
            Translator::SetEntry(
                "$LoreBox_Lumina_Phys_Soulbound",
                FormatBlock(
                    kColorWarn,
                    "Trait · Soulbound",
                    "Physical weapons deal 15% less damage (bound weapons deal +12%).",
                    "",
                    ""));
        } else {
            Translator::EraseEntry("$LoreBox_Lumina_Phys_Soulbound");
        }
    }
}
