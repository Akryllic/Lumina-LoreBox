#pragma once

#include <array>
#include <cstdint>

#include "Forms.h"

namespace Snapshot
{
    struct PlayerState
    {
        bool valid{ false };

        // One-Handed
        bool bladesman30{ false };
        bool bladesman60{ false };
        bool bladesman90{ false };
        bool hackAndSlash30{ false };
        bool hackAndSlash60{ false };
        bool hackAndSlash90{ false };
        bool boneBreaker30{ false };
        bool boneBreaker60{ false };
        bool boneBreaker90{ false };
        bool forceIt{ false };

        // Two-Handed
        bool deepWounds30{ false };
        bool deepWounds60{ false };
        bool apexHunter{ false };
        bool limbsplitter30{ false };
        bool limbsplitter60{ false };
        bool limbsplitter90{ false };
        bool skullcrusher30{ false };
        bool skullcrusher60{ false };
        bool skullcrusher90{ false };

        // Archery and Crossbow
        int quickShotRank{ 0 };
        int pointBlankRank{ 0 };
        bool mobility{ false };
        bool trickShot{ false };
        bool masterRanger{ false };
        int bullseyeRank{ 0 };
        int longDrawRank{ 0 };
        int sniperRank{ 0 };
        bool powerShot{ false };
        bool trophyHunter{ false };
        int pinpointRank{ 0 };
        bool arbalester{ false };
        bool advancedBolts{ false };
        bool luckyArrow{ false };

        // Armor, Gauntlets, Shields, Headgear, Disguise
        bool heavyMaterialMastery{ false };
        bool lightMaterialMastery{ false };
        int phalanxRank{ 0 };
        bool conductivity{ false };
        bool fistsOfSteel{ false };
        bool heavyBlows{ false };
        bool spikedKnuckles{ false };
        bool haymaker{ false };
        bool wayOfTheMonk{ false };
        bool sparringPractice{ false };
        bool drunkenMonkey{ false };
        bool fistsOfDragon{ false };
        bool bulwark{ false };
        bool swordBreaker{ false };
        int battleRushRank{ 0 };
        bool sovereign{ false };
        bool monarch{ false };
        bool outlaw{ false };
        int disguiseRank{ 0 };

        // Block and Shields
        bool skirmishersTarge{ false };
        bool arcaneDischarge{ false };
        bool mirrorWall{ false };
        bool batteringRam{ false };
        bool shieldCharge{ false };
        bool ironBull{ false };
        int spellAegisRank{ 0 };
        bool deflectArrows{ false };
        bool rebound{ false };
        bool conditioning{ false };
        bool unhindered{ false };

        // Enchanting, Smithing, Conjuration
        bool lithomancy{ false };
        bool mysticWeave{ false };
        bool tailor{ false };
        int staffChannelingRank{ 0 };
        bool dragonbloodMasterwork{ false };
        bool apprenticeSmithing{ false };
        bool mysticBinding{ false };
        bool soulStealer{ false };
        bool oblivionBinding{ false };
        bool arcaneStrike{ false };
        bool thirstyBlade{ false };

        // Lumina Classes and Traits
        bool classSkirmisher{ false };
        bool classDeadeye{ false };
        bool classWitcher{ false };
        bool classReaver{ false };
        bool traitDwemercraft{ false };
        bool traitAedricRespite{ false };
        bool traitSoulbound{ false };
        bool traitDuelist{ false };
        bool traitBastion{ false };
        bool traitVanguard{ false };

        // Live numeric attributes
        int maxStamina{ 100 };
        int skillEnchanting{ 15 };
        int skillAlteration{ 15 };
        int skillConjuration{ 15 };
        int skillDestruction{ 15 };
        int skillIllusion{ 15 };
        int skillRestoration{ 15 };

        // Live worn piece counts per Material Mastery set (clamped to 4)
        std::array<std::uint8_t, Forms::kMaterialCount> wornHeavy{};
        std::array<std::uint8_t, Forms::kMaterialCount> wornLight{};
    };

    // Captures current player perks, skills, max Stamina, and worn Material Mastery counts on the main thread.
    [[nodiscard]] PlayerState Capture();
}
