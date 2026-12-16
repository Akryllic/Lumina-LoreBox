#include "PCH.h"
#include "TooltipBuilder.h"

#include <array>
#include <cmath>
#include <format>
#include <string>
#include <string_view>

#include "Forms.h"
#include "Translator.h"

namespace
{
    struct MaterialDesc
    {
        Forms::MaterialKind kind;
        std::string_view keySuffix;
        std::string_view displayName;
        int perPiece;
        std::string_view unit;
        std::string_view effectLabel;
        bool hasHeavy;
        bool hasLight;
    };

    // Exact PoE 2.0.0.0 per-piece values from IWP_AB_HARM_HeavyMaterialMastery_* and PoE_AB_LARM_LightMaterialMastery_*.
    constexpr std::array<MaterialDesc, Forms::kMaterialCount> kMaterials{ {
        { Forms::MaterialKind::kBlades, "Blades", "Blades", 7, "%", "less damage from dragons", true, true },
        { Forms::MaterialKind::kBonemold, "Bonemold", "Bonemold", 5, "%", "Fire Resistance", true, true },
        { Forms::MaterialKind::kChitin, "Chitin", "Chitin", 5, "%", "Shock Resistance", true, true },
        { Forms::MaterialKind::kDaedric, "Daedric", "Daedric", 3, "%", "chance to terrify attackers when hit", true, true },
        { Forms::MaterialKind::kDawnguard, "Dawnguard", "Dawnguard", 7, "%", "less damage from undead", true, true },
        { Forms::MaterialKind::kDragon, "Dragon", "Dragon", 3, "%", "Magic Resistance", true, true },
        { Forms::MaterialKind::kDwarven, "Dwarven", "Dwarven", 3, "%", "Armor Rating", true, true },
        { Forms::MaterialKind::kEbony, "Ebony", "Ebony", 8, "", "Magicka", true, true },
        { Forms::MaterialKind::kElven, "Elven", "Elven", 3, "%", "move speed", true, true },
        { Forms::MaterialKind::kFalmer, "Falmer", "Falmer", 10, "%", "Poison Resistance", true, true },
        { Forms::MaterialKind::kForsworn, "Forsworn", "Forsworn", 5, "%", "Poison & Disease spell damage", true, true },
        { Forms::MaterialKind::kFur, "Fur", "Fur", 4, "%", "Frost Resistance", true, true },
        { Forms::MaterialKind::kGlass, "Glass", "Glass", 3, "%", "Spell Absorption", true, true },
        { Forms::MaterialKind::kHide, "Hide", "Hide", 8, "", "Health", true, true },
        { Forms::MaterialKind::kIron, "Iron", "Iron", 8, "", "Health", true, true },
        { Forms::MaterialKind::kLeather, "Leather", "Leather", 8, "", "Stamina", true, true },
        { Forms::MaterialKind::kNordic, "Nordic", "Nordic", 4, "%", "Shout cooldown reduction", true, true },
        { Forms::MaterialKind::kOrcish, "Orcish", "Orcish", 6, "%", "incoming stagger reduction", true, true },
        { Forms::MaterialKind::kScaled, "Scaled", "Scaled", 5, "%", "Fire Resistance", true, true },
        { Forms::MaterialKind::kStalhrim, "Stalhrim", "Stalhrim", 5, "%", "Frost Resistance", true, true },
        { Forms::MaterialKind::kSteel, "Steel", "Steel", 8, "", "Stamina", true, true },
        { Forms::MaterialKind::kStormcloak, "Stormcloak", "Stormcloak", 7, "%", "less damage from Imperials & Thalmor", true, true },
        { Forms::MaterialKind::kVampire, "Vampire", "Vampire", 8, "", "Magicka & Stamina at night", true, true },
        { Forms::MaterialKind::kStealth, "Stealth", "Stealth", 4, "%", "Sneak effectiveness", false, true },
    } };

    struct DisguiseSpec
    {
        std::string_view keySuffix;
        std::string_view factionName;
        int requiredRank;
    };

    constexpr std::array<DisguiseSpec, 8> kDisguises{ {
        { "Bandit", "Bandit", 1 },
        { "Cultist", "Cultist", 1 },
        { "Falmer", "Falmer", 2 },
        { "Imperial", "Imperial", 1 },
        { "Necromancer", "Necromancer / Warlock", 1 },
        { "Stormcloak", "Stormcloak", 1 },
        { "Thalmor", "Thalmor", 1 },
        { "Vampire", "Vampire", 2 },
    } };

    void PublishMaterial(
        const MaterialDesc& a_mat,
        bool a_isHeavy,
        bool a_hasPerk,
        int a_wornCount)
    {
        const std::string_view weightWord = a_isHeavy ? "Heavy" : "Light";
        const std::string_view color = a_isHeavy ? TooltipBuilder::kColorHeavy : TooltipBuilder::kColorLight;
        const std::string key = std::format("$LoreBox_Lumina_MM_{}_{}", weightWord, a_mat.keySuffix);
        const std::string header = std::format("{} Material · {}", weightWord, a_mat.displayName);
        const std::string perPiece = std::format(
            "+{}{}/piece {} (max +{}{})",
            a_mat.perPiece,
            a_mat.unit,
            a_mat.effectLabel,
            a_mat.perPiece * 4,
            a_mat.unit);

        std::string active;
        std::string guide;
        if (a_hasPerk) {
            if (a_wornCount > 0) {
                active = std::format(
                    "{}/4 worn (+{}{} {})",
                    a_wornCount,
                    a_mat.perPiece * a_wornCount,
                    a_mat.unit,
                    a_mat.effectLabel);
            } else {
                active = std::format("0/4 worn ({} Material Mastery unlocked)", weightWord);
            }
        } else {
            guide = std::format("Perk: {} Material Mastery ({}/4)", weightWord, a_wornCount);
        }

        Translator::SetEntry(key, TooltipBuilder::FormatBlock(color, header, perPiece, active, guide));
    }
}

namespace TooltipBuilder
{
    void RefreshArmorAndGear(const Snapshot::PlayerState& a_st, bool a_hasCalibrePoE)
    {
        // Material Mastery (Heavy 23 + Light 24 entries)
        for (const auto& mat : kMaterials) {
            const auto idx = static_cast<std::size_t>(mat.kind);
            if (mat.hasHeavy) {
                PublishMaterial(mat, true, a_st.heavyMaterialMastery, a_st.wornHeavy[idx]);
            }
            if (mat.hasLight) {
                PublishMaterial(mat, false, a_st.lightMaterialMastery, a_st.wornLight[idx]);
            }
        }

        // Conductive metal armor
        Translator::SetEntry(
            "$LoreBox_Lumina_Conductive",
            FormatBlock(
                kColorWarn,
                "Conductive Metal",
                "Enemy Shock spells with Conductivity deal +5% damage per worn piece.",
                "",
                ""));

        // Light Armor Gauntlets
        {
            const float perStam = a_hasCalibrePoE ? 0.25f : 2.0f;
            const int liveCritDmg = static_cast<int>(std::lround(static_cast<float>(a_st.maxStamina) * perStam));
            std::string active;
            std::string guide;
            if (a_st.wayOfTheMonk) {
                AppendSep(active, std::format("Way of the Monk (15%/35% crit, +{}% crit dmg at {} Stamina)", liveCritDmg, a_st.maxStamina));
            } else {
                AppendSep(guide, std::format("Way of the Monk (15%/35% crit, {}%/Stamina)", a_hasCalibrePoE ? "0.25" : "2"));
            }
            if (a_st.sparringPractice) {
                AppendSep(active, "Sparring Practice (+15% speed, -30% PA Stamina)");
            } else {
                AppendSep(guide, "Sparring Practice");
            }
            if (a_st.drunkenMonkey) {
                AppendSep(active, "Drunken Monkey (+3% combo, 3s ethereal PA)");
            } else {
                AppendSep(guide, "Drunken Monkey Style");
            }
            if (a_st.fistsOfDragon) {
                AppendSep(active, "Fists of the Dragon (elemental unarmed)");
            } else {
                AppendSep(guide, "Fists of the Dragon");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Gauntlets_Light",
                FormatBlock(kColorLight, "Light Gauntlets · Unarmed", "Enables Light Armor unarmed perks.", active, guideLine));
        }

        // Heavy Armor Gauntlets
        {
            std::string active;
            std::string guide;
            if (a_st.fistsOfSteel) {
                AppendSep(active, "Fists of Steel (unarmed += gauntlet AR)");
            } else {
                AppendSep(guide, "Fists of Steel (AR to unarmed)");
            }
            if (a_st.heavyBlows) {
                AppendSep(active, "Heavy Blows (+15% all PA dmg)");
            } else {
                AppendSep(guide, "Heavy Blows (+15% PA)");
            }
            if (a_st.spikedKnuckles) {
                AppendSep(active, "Spiked Knuckles (unarmed bleed)");
            } else {
                AppendSep(guide, "Spiked Knuckles");
            }
            if (a_st.haymaker) {
                AppendSep(active, "Haymaker (PA drains 35 Stamina / knockdown)");
            } else {
                AppendSep(guide, "Haymaker");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Gauntlets_Heavy",
                FormatBlock(kColorHeavy, "Heavy Gauntlets · Unarmed & PA", "Scales unarmed damage and heavy power attacks.", active, guideLine));
        }

        // Light Shield
        {
            std::string active;
            std::string guide;
            if (a_st.skirmishersTarge) {
                AppendSep(active, "Skirmisher's Targe (-50% bash SP, +15% atk speed)");
            } else {
                AppendSep(guide, "Skirmisher's Targe");
            }
            if (a_st.arcaneDischarge) {
                AppendSep(active, "Arcane Discharge (5-block shockwave)");
            } else {
                AppendSep(guide, "Arcane Discharge");
            }
            if (a_st.mirrorWall) {
                AppendSep(active, "Mirror Wall (bash reflects spells)");
            } else {
                AppendSep(guide, "Mirror Wall");
            }
            if (a_st.unhindered) {
                AppendSep(active, "Unhindered (0 weight)");
            }
            if (a_st.spellAegisRank >= 2) {
                AppendSep(active, "Spell Aegis II (75% magic block)");
            } else if (a_st.spellAegisRank == 1) {
                AppendSep(active, "Spell Aegis I (50% magic block)");
            }
            if (a_st.deflectArrows) {
                AppendSep(active, "Deflect Arrows");
            }
            if (a_st.rebound) {
                AppendSep(active, "Rebound (10% reflect)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Light Shield Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Shield_Light",
                FormatBlock(kColorLight, "Light Shield", "Agile shield built for rapid bashes and spell deflection.", active, guideLine));
        }

        // Heavy Shield
        {
            std::string active;
            std::string guide;
            if (a_st.batteringRam) {
                AppendSep(active, "Battering Ram (bash += AR, 20% PA fling)");
            } else {
                AppendSep(guide, "Battering Ram");
            }
            if (a_st.shieldCharge) {
                AppendSep(active, "Shield Charge (sprint knockdown)");
            } else {
                AppendSep(guide, "Shield Charge");
            }
            if (a_st.ironBull) {
                AppendSep(active, "Iron Bull (3x AR charge dmg)");
            } else {
                AppendSep(guide, "Iron Bull");
            }
            if (a_st.conditioning) {
                AppendSep(active, "Conditioning (0 weight)");
            }
            if (a_st.spellAegisRank >= 2) {
                AppendSep(active, "Spell Aegis II (75% magic block)");
            } else if (a_st.spellAegisRank == 1) {
                AppendSep(active, "Spell Aegis I (50% magic block)");
            }
            if (a_st.deflectArrows) {
                AppendSep(active, "Deflect Arrows");
            }
            if (a_st.rebound) {
                AppendSep(active, "Rebound (10% reflect)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Heavy Shield Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Shield_Heavy",
                FormatBlock(kColorHeavy, "Heavy Shield", "Fortified shield built for heavy bashes and charges.", active, guideLine));
        }

        // Light and Heavy Cuirass perk / Class / Trait hooks (only shown when active to keep armor cards compact)
        {
            std::string active;
            if (a_st.battleRushRank >= 2) {
                AppendSep(active, "Battle Rush II (+50% combat-start Stamina, +150% regen)");
            } else if (a_st.battleRushRank == 1) {
                AppendSep(active, "Battle Rush I (+30% combat-start Stamina, +100% regen)");
            }
            if (a_st.classSkirmisher) {
                AppendSep(active, "Skirmisher (+20% move speed while drawing a bow, no Heavy)");
            }
            if (a_st.traitVanguard) {
                AppendSep(active, "Vanguard (sprint/dodge +12% AR, +8% atk speed)");
            }
            if (!active.empty()) {
                Translator::SetEntry(
                    "$LoreBox_Lumina_Cuirass_Light",
                    FormatBlock(kColorLight, "Light Cuirass Synergy", "", active, ""));
            } else {
                Translator::EraseEntry("$LoreBox_Lumina_Cuirass_Light");
            }
        }
        {
            std::string active;
            if (a_st.bulwark) {
                AppendSep(active, "Bulwark (-50% incoming PA dmg)");
            }
            if (a_st.swordBreaker) {
                AppendSep(active, "Sword Breaker (-20% attacker dmg, -10 SP)");
            }
            if (a_st.traitBastion) {
                AppendSep(active, "Bastion (block/PA +12% AR, +20% stagger resist)");
            }
            if (!active.empty()) {
                Translator::SetEntry(
                    "$LoreBox_Lumina_Cuirass_Heavy",
                    FormatBlock(kColorHeavy, "Heavy Cuirass Synergy", "", active, ""));
            } else {
                Translator::EraseEntry("$LoreBox_Lumina_Cuirass_Heavy");
            }
        }

        // Monarch / Sovereign headgear
        {
            std::string active;
            std::string guide;
            if (a_st.sovereign) {
                AppendSep(active, "Sovereign (counts as Heavy helmet)");
            } else {
                AppendSep(guide, "Sovereign (Heavy)");
            }
            if (a_st.monarch) {
                AppendSep(active, "Monarch (counts as Light helmet)");
            } else {
                AppendSep(guide, "Monarch (Light)");
            }
            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Head_Royal",
                FormatBlock(kColorCopper, "Royal Headgear", "Counts as a matching helmet for full-set armor perks.", active, guideLine));
        }

        // Outlaw face-concealing headgear
        Translator::SetEntry(
            "$LoreBox_Lumina_Head_Outlaw",
            FormatBlock(
                kColorGuide,
                "Conceals Face",
                "Greatly reduces crime witness distance.",
                a_st.outlaw ? "Outlaw" : "",
                a_st.outlaw ? "" : "Perk: Outlaw (Sneak)"));

        // Perfect Disguise faction gear
        for (const auto& d : kDisguises) {
            const bool unlocked = a_st.disguiseRank >= d.requiredRank;
            const std::string rankStr = d.requiredRank >= 2 ? "Perfect Disguise II" : "Perfect Disguise I";
            Translator::SetEntry(
                std::format("$LoreBox_Lumina_Disguise_{}", d.keySuffix),
                FormatBlock(
                    kColorArcane,
                    std::format("Faction Disguise · {}", d.factionName),
                    "Wearing a full set lets you walk among this faction undetected.",
                    unlocked ? rankStr : "",
                    unlocked ? "" : std::format("Perk: {} (Speech)", rankStr)));
        }
    }
}
