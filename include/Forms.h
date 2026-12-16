#pragma once

#include <array>
#include <cstddef>

namespace Forms
{
    enum class MaterialKind : std::size_t
    {
        kBlades = 0,
        kBonemold,
        kChitin,
        kDaedric,
        kDawnguard,
        kDragon,
        kDwarven,
        kEbony,
        kElven,
        kFalmer,
        kForsworn,
        kFur,
        kGlass,
        kHide,
        kIron,
        kLeather,
        kNordic,
        kOrcish,
        kScaled,
        kStalhrim,
        kSteel,
        kStormcloak,
        kVampire,
        kStealth,
        kCount
    };

    inline constexpr std::size_t kMaterialCount = static_cast<std::size_t>(MaterialKind::kCount);

    struct Registry
    {
        bool hasPoE{ false };
        bool hasCalibrePoE{ false };
        bool hasLuminaClasses{ false };

        // One-Handed aspect perks
        RE::BGSPerk* perkBladesman30{ nullptr };
        RE::BGSPerk* perkBladesman60{ nullptr };
        RE::BGSPerk* perkBladesman90{ nullptr };
        RE::BGSPerk* perkHackAndSlash30{ nullptr };
        RE::BGSPerk* perkHackAndSlash60{ nullptr };
        RE::BGSPerk* perkHackAndSlash90{ nullptr };
        RE::BGSPerk* perkBoneBreaker30{ nullptr };
        RE::BGSPerk* perkBoneBreaker60{ nullptr };
        RE::BGSPerk* perkBoneBreaker90{ nullptr };
        RE::BGSPerk* perkForceIt{ nullptr };

        // Two-Handed aspect perks
        RE::BGSPerk* perkDeepWounds30{ nullptr };
        RE::BGSPerk* perkDeepWounds60{ nullptr };
        RE::BGSPerk* perkApexHunter{ nullptr };
        RE::BGSPerk* perkLimbsplitter30{ nullptr };
        RE::BGSPerk* perkLimbsplitter60{ nullptr };
        RE::BGSPerk* perkLimbsplitter90{ nullptr };
        RE::BGSPerk* perkSkullcrusher30{ nullptr };
        RE::BGSPerk* perkSkullcrusher60{ nullptr };
        RE::BGSPerk* perkSkullcrusher90{ nullptr };

        // Archery and Crossbow perks
        RE::BGSPerk* perkQuickShot1{ nullptr };
        RE::BGSPerk* perkQuickShot2{ nullptr };
        RE::BGSPerk* perkPointBlank1{ nullptr };
        RE::BGSPerk* perkPointBlank2{ nullptr };
        RE::BGSPerk* perkMobility{ nullptr };
        RE::BGSPerk* perkTrickShot{ nullptr };
        RE::BGSPerk* perkMasterRanger{ nullptr };
        RE::BGSPerk* perkBullseye1{ nullptr };
        RE::BGSPerk* perkBullseye2{ nullptr };
        RE::BGSPerk* perkLongDraw1{ nullptr };
        RE::BGSPerk* perkLongDraw2{ nullptr };
        RE::BGSPerk* perkSniper1{ nullptr };
        RE::BGSPerk* perkSniper2{ nullptr };
        RE::BGSPerk* perkPowerShot{ nullptr };
        RE::BGSPerk* perkTrophyHunter{ nullptr };
        RE::BGSPerk* perkPinpoint1{ nullptr };
        RE::BGSPerk* perkPinpoint2{ nullptr };
        RE::BGSPerk* perkArbalester{ nullptr };
        RE::BGSPerk* perkAdvancedBolts{ nullptr };
        RE::BGSPerk* perkLuckyArrow{ nullptr };

        // Armor, Gauntlet, Shield, Headgear, and Disguise perks
        RE::BGSPerk* perkHeavyMaterialMastery{ nullptr };
        RE::BGSPerk* perkLightMaterialMastery{ nullptr };
        RE::BGSPerk* perkPhalanx1{ nullptr };
        RE::BGSPerk* perkPhalanx2{ nullptr };
        RE::BGSPerk* perkConductivity{ nullptr };
        RE::BGSPerk* perkFistsOfSteel{ nullptr };
        RE::BGSPerk* perkHeavyBlows{ nullptr };
        RE::BGSPerk* perkSpikedKnuckles{ nullptr };
        RE::BGSPerk* perkHaymaker{ nullptr };
        RE::BGSPerk* perkWayOfTheMonk{ nullptr };
        RE::BGSPerk* perkSparringPractice{ nullptr };
        RE::BGSPerk* perkDrunkenMonkey{ nullptr };
        RE::BGSPerk* perkFistsOfDragon{ nullptr };
        RE::BGSPerk* perkBulwark{ nullptr };
        RE::BGSPerk* perkSwordBreaker{ nullptr };
        RE::BGSPerk* perkBattleRush1{ nullptr };
        RE::BGSPerk* perkBattleRush2{ nullptr };
        RE::BGSPerk* perkSovereign{ nullptr };
        RE::BGSPerk* perkMonarch{ nullptr };
        RE::BGSPerk* perkOutlaw{ nullptr };
        RE::BGSPerk* perkDisguise1{ nullptr };
        RE::BGSPerk* perkDisguise2{ nullptr };

        // Block and Shield perks
        RE::BGSPerk* perkSkirmishersTarge{ nullptr };
        RE::BGSPerk* perkArcaneDischarge{ nullptr };
        RE::BGSPerk* perkMirrorWall{ nullptr };
        RE::BGSPerk* perkBatteringRam{ nullptr };
        RE::BGSPerk* perkShieldCharge{ nullptr };
        RE::BGSPerk* perkIronBull{ nullptr };
        RE::BGSPerk* perkSpellAegis1{ nullptr };
        RE::BGSPerk* perkSpellAegis2{ nullptr };
        RE::BGSPerk* perkDeflectArrows{ nullptr };
        RE::BGSPerk* perkRebound{ nullptr };
        RE::BGSPerk* perkConditioning{ nullptr };
        RE::BGSPerk* perkUnhindered{ nullptr };

        // Enchanting, Smithing, Conjuration, and Silver perks
        RE::BGSPerk* perkLithomancy{ nullptr };
        RE::BGSPerk* perkMysticWeave{ nullptr };
        RE::BGSPerk* perkTailor{ nullptr };
        RE::BGSPerk* perkStaffChanneling1{ nullptr };
        RE::BGSPerk* perkStaffChanneling2{ nullptr };
        RE::BGSPerk* perkDragonbloodMasterwork{ nullptr };
        RE::BGSPerk* perkApprenticeSmithing{ nullptr };
        RE::BGSPerk* perkMysticBinding{ nullptr };
        RE::BGSPerk* perkSoulStealer{ nullptr };
        RE::BGSPerk* perkOblivionBinding{ nullptr };
        RE::BGSPerk* perkArcaneStrike{ nullptr };
        RE::BGSPerk* perkThirstyBlade{ nullptr };

        // Lumina Classes and Traits perks (soft resolved by EditorID and local FormID fallback)
        RE::BGSPerk* perkClassSkirmisher{ nullptr };
        RE::BGSPerk* perkClassDeadeye{ nullptr };
        RE::BGSPerk* perkClassWitcher{ nullptr };
        RE::BGSPerk* perkClassReaver{ nullptr };
        RE::BGSPerk* perkTraitDwemercraft{ nullptr };
        RE::BGSPerk* perkTraitAedricRespite{ nullptr };
        RE::BGSPerk* perkTraitSoulbound{ nullptr };
        RE::BGSPerk* perkTraitDuelist{ nullptr };
        RE::BGSPerk* perkTraitBastion{ nullptr };
        RE::BGSPerk* perkTraitVanguard{ nullptr };

        // Material Mastery keywords for live worn piece counting
        std::array<RE::BGSKeyword*, kMaterialCount> kwHeavyMaterial{};
        std::array<RE::BGSKeyword*, kMaterialCount> kwLightMaterial{};
    };

    // Resolves all optional perks and keywords once on kDataLoaded; safe if any mod is absent.
    void ResolveAll();

    // Returns the cached form registry populated by ResolveAll.
    [[nodiscard]] const Registry& Get() noexcept;
}
