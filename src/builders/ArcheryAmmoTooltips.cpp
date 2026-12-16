#include "PCH.h"
#include "TooltipBuilder.h"

#include <format>
#include <string>

#include "Translator.h"

namespace TooltipBuilder
{
    void RefreshArcheryAndAmmo(const Snapshot::PlayerState& a_st, bool a_hasCalibrePoE)
    {
        // Shortbow
        {
            std::string active;
            std::string guide;
            if (a_st.quickShotRank >= 2) {
                AppendSep(active, "Quick Shot II (+40% draw)");
            } else if (a_st.quickShotRank == 1) {
                AppendSep(active, "Quick Shot I (+20% draw)");
            } else {
                AppendSep(guide, "Quick Shot");
            }
            if (a_st.pointBlankRank >= 2) {
                AppendSep(active, "Point Blank II (+35% <=10 ft)");
            } else if (a_st.pointBlankRank == 1) {
                AppendSep(active, "Point Blank I (+20% <=10 ft)");
            } else {
                AppendSep(guide, "Point Blank");
            }
            if (a_st.mobility) {
                AppendSep(active, "Mobility (full move speed)");
            } else {
                AppendSep(guide, "Mobility");
            }
            const std::string trickDmg = a_hasCalibrePoE ? "+50% crit dmg" : "+100% crit dmg";
            if (a_st.trickShot) {
                AppendSep(active, std::format("Trick Shot (+10% stacking crit, {})", trickDmg));
            } else {
                AppendSep(guide, "Trick Shot");
            }
            if (a_st.masterRanger) {
                AppendSep(active, "Master Ranger (+30% snap-shot, +15% flank)");
            } else {
                AppendSep(guide, "Master Ranger");
            }
            if (a_st.bullseyeRank >= 2) {
                AppendSep(active, "Bullseye II (+15% crit, +50% crit dmg)");
            } else if (a_st.bullseyeRank == 1) {
                AppendSep(active, "Bullseye I (+10% crit, +25% crit dmg)");
            }
            if (a_st.classSkirmisher) {
                AppendSep(active, "Skirmisher (+25% dmg, +15% crit, +12 SP at 7 to 28m; +20% draw move in Light)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Shortbow",
                FormatBlock(kColorShortbow, "Archery · Shortbow", "Fast draw, close-range skirmish bow.", active, guideLine));
        }

        // Longbow
        {
            std::string active;
            std::string guide;
            if (a_st.longDrawRank >= 2) {
                AppendSep(active, "Long Draw II (5s draw, +50% dmg)");
            } else if (a_st.longDrawRank == 1) {
                AppendSep(active, "Long Draw I (3.5s draw, +30% dmg)");
            } else {
                AppendSep(guide, "Long Draw");
            }
            if (a_st.sniperRank >= 2) {
                AppendSep(active, "Sniper II (+85% >100 ft)");
            } else if (a_st.sniperRank == 1) {
                AppendSep(active, "Sniper I (+60% >100 ft)");
            } else {
                AppendSep(guide, "Sniper");
            }
            if (a_st.powerShot) {
                AppendSep(active, "Power Shot (50% stagger)");
            } else {
                AppendSep(guide, "Power Shot");
            }
            if (a_st.trophyHunter) {
                AppendSep(active, "Trophy Hunter (+10% crit, +1% dmg/one-shot)");
            } else {
                AppendSep(guide, "Trophy Hunter");
            }
            if (a_st.masterRanger) {
                AppendSep(active, "Master Ranger (15%+ knockdown)");
            } else {
                AppendSep(guide, "Master Ranger");
            }
            if (a_st.bullseyeRank >= 2) {
                AppendSep(active, "Bullseye II (+15% crit, +50% crit dmg)");
            } else if (a_st.bullseyeRank == 1) {
                AppendSep(active, "Bullseye I (+10% crit, +25% crit dmg)");
            }
            if (a_st.classSkirmisher) {
                AppendSep(active, "Skirmisher (+25% dmg, +15% crit, +12 SP at 7 to 28m; +20% draw move in Light)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Longbow",
                FormatBlock(kColorLongbow, "Archery · Longbow", "Heavy draw, long-range precision bow.", active, guideLine));
        }

        // Crossbow
        {
            std::string active;
            std::string guide;
            if (a_st.quickShotRank >= 2) {
                AppendSep(active, "Quick Shot II (+30% reload)");
            } else if (a_st.quickShotRank == 1) {
                AppendSep(active, "Quick Shot I (+15% reload)");
            } else {
                AppendSep(guide, "Quick Shot");
            }
            if (a_st.pinpointRank >= 2) {
                AppendSep(active, "Pinpoint II (Head 1.6x/6s silence, Arm -30%/20s, Leg -50%/20s)");
            } else if (a_st.pinpointRank == 1) {
                AppendSep(active, "Pinpoint I (Head 1.3x/3s silence, Arm -15%/10s, Leg -35%/10s)");
            } else {
                AppendSep(guide, "Pinpoint Precision");
            }
            if (a_st.masterRanger) {
                AppendSep(active, "Master Ranger (2 Arbalester mods)");
            } else if (a_st.arbalester) {
                AppendSep(active, "Arbalester (forge mods)");
            } else {
                AppendSep(guide, "Arbalester");
            }
            if (a_st.bullseyeRank >= 2) {
                AppendSep(active, "Bullseye II (+15% crit, +50% crit dmg)");
            } else if (a_st.bullseyeRank == 1) {
                AppendSep(active, "Bullseye I (+10% crit, +25% crit dmg)");
            }
            if (a_st.classDeadeye) {
                AppendSep(active, "Deadeye (30% AP, +15% crit, +15% 12 to 25m / +30% >25m)");
            }

            const std::string guideLine = guide.empty() ? std::string{} : std::format("Perks: {}", guide);
            Translator::SetEntry(
                "$LoreBox_Lumina_Crossbow",
                FormatBlock(kColorCrossbow, "Archery · Crossbow", "High-impact bolts with forge upgrades.", active, guideLine));
        }

        // Arbalester crossbow upgrades
        Translator::SetEntry(
            "$LoreBox_Lumina_Xbow_Recurve",
            FormatBlock(kColorCrossbow, "Arbalester · Recurve", "Bolts deal +30% damage.", "", ""));
        Translator::SetEntry(
            "$LoreBox_Lumina_Xbow_SpringLoaded",
            FormatBlock(kColorCrossbow, "Arbalester · Spring-Loaded", "Bolts can knock targets down (-15% reload speed).", "", ""));
        Translator::SetEntry(
            "$LoreBox_Lumina_Xbow_LightWeight",
            FormatBlock(kColorCrossbow, "Arbalester · Light-Weight", "Lighter frame with +15% faster reload speed.", "", ""));
        Translator::SetEntry(
            "$LoreBox_Lumina_Xbow_Silenced",
            FormatBlock(kColorCrossbow, "Arbalester · Silenced", "Silent shots with +50% sneak attack damage (-15% reload speed).", "", ""));

        // Ammunition Phalanx tiers
        {
            const std::string phalanxNote = a_st.phalanxRank >= 1
                ? "Your Phalanx I negates this tier in full Heavy Armor."
                : "Perk: Phalanx I (Heavy Armor) negates below-Steel ammo.";
            Translator::SetEntry(
                "$LoreBox_Lumina_Ammo_LowTier",
                FormatBlock(
                    kColorGuide,
                    "Ammunition · Below Steel",
                    "Deflected for 0 damage by full Heavy Armor with Phalanx I.",
                    a_st.phalanxRank >= 1 ? "Phalanx I" : "",
                    a_st.phalanxRank >= 1 ? "" : phalanxNote));
        }
        {
            const std::string phalanxNote = a_st.phalanxRank >= 2
                ? "Your Phalanx II halves this tier in full Heavy Armor."
                : "Perk: Phalanx II (Heavy Armor) halves Steel+ ammo.";
            Translator::SetEntry(
                "$LoreBox_Lumina_Ammo_SteelPlus",
                FormatBlock(
                    kColorSilver,
                    "Ammunition · Steel+",
                    "Pierces Phalanx I; halved by full Heavy Armor with Phalanx II.",
                    a_st.phalanxRank >= 2 ? "Phalanx II" : "",
                    a_st.phalanxRank >= 2 ? "" : phalanxNote));
        }

        // Advanced Bolts and Lucky Ammo
        Translator::SetEntry(
            "$LoreBox_Lumina_Bolt_Barbed",
            FormatBlock(
                kColorBladed,
                "Advanced Bolt · Barbed",
                "Inflicts 3 bleeding damage/s for 6s.",
                a_st.advancedBolts ? "Advanced Bolts" : "",
                a_st.advancedBolts ? "" : "Crafted with Advanced Bolts (Archery)."));
        Translator::SetEntry(
            "$LoreBox_Lumina_Bolt_Broadhead",
            FormatBlock(
                kColorPiercing,
                "Advanced Bolt · Broadhead",
                "Ignores 50% of the target's armor.",
                a_st.advancedBolts ? "Advanced Bolts" : "",
                a_st.advancedBolts ? "" : "Crafted with Advanced Bolts (Archery)."));
        Translator::SetEntry(
            "$LoreBox_Lumina_Ammo_Lucky",
            FormatBlock(
                kColorActive,
                "Lucky Ammunition",
                "Always lands a critical hit when fired.",
                a_st.luckyArrow ? "Lucky Arrow" : "",
                a_st.luckyArrow ? "" : "Scavenged via Lucky Arrow (Archery)."));
    }
}
