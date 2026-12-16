#include "PCH.h"
#include "Forms.h"

#include <string_view>

namespace
{
    Forms::Registry g_forms{};

    constexpr std::string_view kSkyrim = "Skyrim.esm";
    constexpr std::string_view kPoE = "PathsOfEmpyrean.esp";
    constexpr std::string_view kCalibrePoE = "Calibre - Paths of Empyrean.esp";
    constexpr std::string_view kLuminaClasses = "Lumina - Classes.esp";

    template <class T>
    [[nodiscard]] T* LookupSoft(RE::TESDataHandler* a_dh, std::string_view a_edid, RE::FormID a_localID, std::string_view a_plugin)
    {
        if (!a_edid.empty()) {
            if (auto* byEdid = RE::TESForm::LookupByEditorID<T>(a_edid)) {
                return byEdid;
            }
        }
        if (a_dh && a_localID != 0 && !a_plugin.empty()) {
            return a_dh->LookupForm<T>(a_localID, a_plugin);
        }
        return nullptr;
    }

    [[nodiscard]] RE::BGSPerk* ResolvePerk(RE::TESDataHandler* a_dh, std::string_view a_edid, RE::FormID a_localID, std::string_view a_plugin)
    {
        return LookupSoft<RE::BGSPerk>(a_dh, a_edid, a_localID, a_plugin);
    }

    [[nodiscard]] bool IsPluginLoaded(RE::TESDataHandler* a_dh, std::string_view a_name) noexcept
    {
        return a_dh && (a_dh->LookupLoadedModByName(a_name) != nullptr || a_dh->LookupLoadedLightModByName(a_name) != nullptr);
    }

    [[nodiscard]] RE::BGSKeyword* ResolveKeyword(RE::TESDataHandler* a_dh, std::string_view a_edid, RE::FormID a_localID, std::string_view a_plugin)
    {
        return LookupSoft<RE::BGSKeyword>(a_dh, a_edid, a_localID, a_plugin);
    }
}

namespace Forms
{
    void ResolveAll()
    {
        g_forms = Registry{};
        auto* dh = RE::TESDataHandler::GetSingleton();
        if (!dh) {
            logger::error("Forms::ResolveAll: TESDataHandler unavailable.");
            return;
        }

        g_forms.hasPoE = IsPluginLoaded(dh, kPoE);
        g_forms.hasCalibrePoE = IsPluginLoaded(dh, kCalibrePoE);
        g_forms.hasLuminaClasses = IsPluginLoaded(dh, kLuminaClasses);

        // One-Handed aspect perks
        g_forms.perkBladesman30 = ResolvePerk(dh, "Bladesman30", 0x0005F56F, kSkyrim);
        g_forms.perkBladesman60 = ResolvePerk(dh, "Bladesman60", 0x000C1E90, kSkyrim);
        g_forms.perkBladesman90 = ResolvePerk(dh, "Bladesman90", 0x000C1E91, kSkyrim);
        g_forms.perkHackAndSlash30 = ResolvePerk(dh, "HackAndSlash30", 0x0003FFFA, kSkyrim);
        g_forms.perkHackAndSlash60 = ResolvePerk(dh, "HackAndSlash60", 0x000C3678, kSkyrim);
        g_forms.perkHackAndSlash90 = ResolvePerk(dh, "HackAndSlash90", 0x000C3679, kSkyrim);
        g_forms.perkBoneBreaker30 = ResolvePerk(dh, "BoneBreaker30", 0x0005F592, kSkyrim);
        g_forms.perkBoneBreaker60 = ResolvePerk(dh, "BoneBreaker60", 0x000C1E92, kSkyrim);
        g_forms.perkBoneBreaker90 = ResolvePerk(dh, "BoneBreaker90", 0x000C1E93, kSkyrim);
        g_forms.perkForceIt = ResolvePerk(dh, "ISP_PERK_LOCK_ForceIt", 0x0010D5E4, kPoE);

        // Two-Handed aspect perks
        g_forms.perkDeepWounds30 = ResolvePerk(dh, "DeepWounds30", 0x0003AF83, kSkyrim);
        g_forms.perkDeepWounds60 = ResolvePerk(dh, "DeepWounds60", 0x000C1E94, kSkyrim);
        g_forms.perkApexHunter = ResolvePerk(dh, "PoE_PERK_2H_ApexHunter", 0x00488110, kPoE);
        g_forms.perkLimbsplitter30 = ResolvePerk(dh, "Limbsplitter30", 0x000C5C05, kSkyrim);
        g_forms.perkLimbsplitter60 = ResolvePerk(dh, "Limbsplitter60", 0x000C5C06, kSkyrim);
        g_forms.perkLimbsplitter90 = ResolvePerk(dh, "Limbsplitter90", 0x000C5C07, kSkyrim);
        g_forms.perkSkullcrusher30 = ResolvePerk(dh, "Skullcrusher30", 0x0003AF84, kSkyrim);
        g_forms.perkSkullcrusher60 = ResolvePerk(dh, "Skullcrusher60", 0x000C1E96, kSkyrim);
        g_forms.perkSkullcrusher90 = ResolvePerk(dh, "Skullcrusher90", 0x000C1E97, kSkyrim);

        // Archery and Crossbow perks
        g_forms.perkQuickShot1 = ResolvePerk(dh, "QuickShot", 0x00105F19, kSkyrim);
        g_forms.perkQuickShot2 = ResolvePerk(dh, "PoE_PERK_ARCH_QuickShot2", 0x0015C0A6, kPoE);
        g_forms.perkPointBlank1 = ResolvePerk(dh, "PoE_PERK_ARCH_PointBlank1", 0x001611A7, kPoE);
        g_forms.perkPointBlank2 = ResolvePerk(dh, "PoE_PERK_ARCH_PointBlank2", 0x00189AEC, kPoE);
        g_forms.perkMobility = ResolvePerk(dh, "Ranger", 0x00058F63, kSkyrim);
        g_forms.perkTrickShot = ResolvePerk(dh, "PoE_PERK_ARCH_TrickShot", 0x001662AC, kPoE);
        g_forms.perkMasterRanger = ResolvePerk(dh, "PoE_PERK_ARCH_MasterRanger", 0x001662BF, kPoE);
        g_forms.perkBullseye1 = ResolvePerk(dh, "PoE_PERK_ARCH_Bullseye1", 0x00189AEA, kPoE);
        g_forms.perkBullseye2 = ResolvePerk(dh, "PoE_PERK_ARCH_Bullseye2", 0x00189AEB, kPoE);
        g_forms.perkLongDraw1 = ResolvePerk(dh, "PoE_PERK_ARCH_LongDraw1", 0x001662B3, kPoE);
        g_forms.perkLongDraw2 = ResolvePerk(dh, "PoE_PERK_ARCH_LongDraw2", 0x001662B4, kPoE);
        g_forms.perkSniper1 = ResolvePerk(dh, "PoE_PERK_ARCH_Sniper1", 0x001662B7, kPoE);
        g_forms.perkSniper2 = ResolvePerk(dh, "PoE_PERK_ARCH_Sniper2", 0x00189AED, kPoE);
        g_forms.perkPowerShot = ResolvePerk(dh, "PoE_PERK_ARCH_PowerShot", 0x001662B9, kPoE);
        g_forms.perkTrophyHunter = ResolvePerk(dh, "PoE_PERK_ARCH_TrophyHunter", 0x001662BC, kPoE);
        g_forms.perkPinpoint1 = ResolvePerk(dh, "PoE_PERK_ARCH_PinpointPrecision1", 0x001662BE, kPoE);
        g_forms.perkPinpoint2 = ResolvePerk(dh, "PoE_PERK_ARCH_PinpointPrecision2", 0x0018EBF6, kPoE);
        g_forms.perkArbalester = ResolvePerk(dh, "PoE_PERK_ARCH_Arbalester", 0x001662BD, kPoE);
        g_forms.perkAdvancedBolts = ResolvePerk(dh, "PoE_PERK_ARCH_AdvancedBolts", 0x000290CF, kPoE);
        g_forms.perkLuckyArrow = ResolvePerk(dh, "PoE_PERK_ARCH_LuckyArrow", 0x0018EBF7, kPoE);

        // Armor, Gauntlet, Shield, Headgear, and Disguise perks
        g_forms.perkHeavyMaterialMastery = ResolvePerk(dh, "IWP_PERK_HARM_HeavyMaterialMastery", 0x001A81DC, kPoE);
        g_forms.perkLightMaterialMastery = ResolvePerk(dh, "PoE_PERK_LARM_LightMaterialMastery", 0x0038F9FA, kPoE);
        g_forms.perkPhalanx1 = ResolvePerk(dh, "IWP_PERK_HARM_Phalanx1", 0x001A30AB, kPoE);
        g_forms.perkPhalanx2 = ResolvePerk(dh, "IWP_PERK_HARM_Phalanx2", 0x001A30AD, kPoE);
        g_forms.perkConductivity = ResolvePerk(dh, "PoE_PERK_DES_Conductivity1", 0x00000C1B, kPoE);
        g_forms.perkFistsOfSteel = ResolvePerk(dh, "FistsOfSteel", 0x00058F6E, kSkyrim);
        g_forms.perkHeavyBlows = ResolvePerk(dh, "IWP_PERK_HARM_HeavyBlows", 0x001E4EE0, kPoE);
        g_forms.perkSpikedKnuckles = ResolvePerk(dh, "IWP_PERK_HARM_SpikedKnuckles", 0x001D0AB4, kPoE);
        g_forms.perkHaymaker = ResolvePerk(dh, "IWP_PERK_HARM_Haymaker", 0x001A81DB, kPoE);
        g_forms.perkWayOfTheMonk = ResolvePerk(dh, "PoE_PERK_LARM_WayOfTheMonk", 0x0038F9FB, kPoE);
        g_forms.perkSparringPractice = ResolvePerk(dh, "PoE_PERK_LARM_SparringPractice", 0x0038FA25, kPoE);
        g_forms.perkDrunkenMonkey = ResolvePerk(dh, "PoE_PERK_LARM_DrunkenMonkeyStyle", 0x0038FA2F, kPoE);
        g_forms.perkFistsOfDragon = ResolvePerk(dh, "PoE_PERK_LARM_HiddenDragonStyle", 0x0038FA30, kPoE);
        g_forms.perkBulwark = ResolvePerk(dh, "IWP_PERK_HARM_Bulwark", 0x001E4EC6, kPoE);
        g_forms.perkSwordBreaker = ResolvePerk(dh, "IWP_PERK_HARM_SwordBreaker", 0x001E4EE1, kPoE);
        g_forms.perkBattleRush1 = ResolvePerk(dh, "PoE_PERK_LARM_BattleRush1", 0x0038F9FF, kPoE);
        g_forms.perkBattleRush2 = ResolvePerk(dh, "PoE_PERK_LARM_BattleRush2", 0x0038FA00, kPoE);
        g_forms.perkSovereign = ResolvePerk(dh, "IWP_PERK_HARM_Sovereign", 0x001DFDBB, kPoE);
        g_forms.perkMonarch = ResolvePerk(dh, "PoE_PERK_LARM_Monarch", 0x0038F9FC, kPoE);
        g_forms.perkOutlaw = ResolvePerk(dh, "PoE_PERK_SNEAK_Outlaw", 0x000B71AC, kPoE);
        g_forms.perkDisguise1 = ResolvePerk(dh, "ISP_PERK_SPEECH_PerfectDisguise1", 0x00060E7A, kPoE);
        g_forms.perkDisguise2 = ResolvePerk(dh, "ISP_PERK_SPEECH_PerfectDisguise2", 0x00024560, kPoE);

        // Block and Shield perks
        g_forms.perkSkirmishersTarge = ResolvePerk(dh, "PoE_PERK_BLOCK_SkirmishersTarge", 0x0053E786, kPoE);
        g_forms.perkArcaneDischarge = ResolvePerk(dh, "PoE_PERK_BLOCK_ArcaneDischarge", 0x0058A80A, kPoE);
        g_forms.perkMirrorWall = ResolvePerk(dh, "PoE_PERK_BLOCK_MirrorWall", 0x0058A809, kPoE);
        g_forms.perkBatteringRam = ResolvePerk(dh, "PoE_PERK_BLOCK_BatteringRam", 0x0052A379, kPoE);
        g_forms.perkShieldCharge = ResolvePerk(dh, "ShieldCharge", 0x00058F6A, kSkyrim);
        g_forms.perkIronBull = ResolvePerk(dh, "PoE_PERK_BLOCK_IronBull", 0x0053E797, kPoE);
        g_forms.perkSpellAegis1 = ResolvePerk(dh, "ElementalProtection", 0x00058F69, kSkyrim);
        g_forms.perkSpellAegis2 = ResolvePerk(dh, "PoE_PERK_BLOCK_SpellAegis2", 0x005805EF, kPoE);
        g_forms.perkDeflectArrows = ResolvePerk(dh, "DeflectArrows", 0x00058F68, kSkyrim);
        g_forms.perkRebound = ResolvePerk(dh, "PoE_PERK_BLOCK_Rebound", 0x0058A80B, kPoE);
        g_forms.perkConditioning = ResolvePerk(dh, "Conditioning", 0x00058F6D, kSkyrim);
        g_forms.perkUnhindered = ResolvePerk(dh, "Unhindered", 0x00051B1C, kSkyrim);

        // Enchanting, Smithing, and Conjuration perks
        g_forms.perkLithomancy = ResolvePerk(dh, "PoE_PERK_ENCH_Lithomancy", 0x00000C23, kPoE);
        g_forms.perkMysticWeave = ResolvePerk(dh, "PoE_PERK_ENCH_MysticWeave", 0x00000BBA, kPoE);
        g_forms.perkTailor = ResolvePerk(dh, "IWP_PERK_SMITH_Tailor", 0x0000FB50, kPoE);
        g_forms.perkStaffChanneling1 = ResolvePerk(dh, "PoE_PERK_ENCH_StaffChanneling1", 0x00226EED, kPoE);
        g_forms.perkStaffChanneling2 = ResolvePerk(dh, "PoE_PERK_ENCH_StaffChanneling2", 0x00226EF0, kPoE);
        g_forms.perkDragonbloodMasterwork = ResolvePerk(dh, "PoE_PERK_SMITH_DragonbloodMasterwork", 0x00014C65, kPoE);
        g_forms.perkApprenticeSmithing = ResolvePerk(dh, "IWP_PERK_SMITH_ApprenticeSmithing", 0x000008A2, kPoE);
        g_forms.perkMysticBinding = ResolvePerk(dh, "MysticBinding", 0x000640B3, kSkyrim);
        g_forms.perkSoulStealer = ResolvePerk(dh, "SoulStealer", 0x000D799E, kSkyrim);
        g_forms.perkOblivionBinding = ResolvePerk(dh, "OblivionBinding", 0x000D799C, kSkyrim);
        g_forms.perkArcaneStrike = ResolvePerk(dh, "PoE_PERK_CON_ArcaneStrike", 0x00000BCE, kPoE);
        g_forms.perkThirstyBlade = ResolvePerk(dh, "PoE_PERK_CON_ThirstyBlade", 0x00000BCB, kPoE);

        // Lumina Classes and Traits perks
        g_forms.perkClassSkirmisher = ResolvePerk(dh, "LC_ClassSkirmisher", 0x000009B0, kLuminaClasses);
        g_forms.perkClassDeadeye = ResolvePerk(dh, "LC_ClassDeadeye", 0x00000980, kLuminaClasses);
        g_forms.perkClassWitcher = ResolvePerk(dh, "LC_ClassWitcher", 0x00000970, kLuminaClasses);
        g_forms.perkClassReaver = ResolvePerk(dh, "LC_ClassReaver", 0x00000940, kLuminaClasses);
        g_forms.perkTraitDwemercraft = ResolvePerk(dh, "LC_TraitDwemercraft", 0x00000A38, kLuminaClasses);
        g_forms.perkTraitAedricRespite = ResolvePerk(dh, "LC_TraitAedricRespite", 0x00000A00, kLuminaClasses);
        g_forms.perkTraitSoulbound = ResolvePerk(dh, "LC_TraitSoulbound", 0x00000A6C, kLuminaClasses);
        g_forms.perkTraitDuelist = ResolvePerk(dh, "LC_TraitDuelist", 0x00000A30, kLuminaClasses);
        g_forms.perkTraitBastion = ResolvePerk(dh, "LC_TraitBastion", 0x00000A18, kLuminaClasses);
        g_forms.perkTraitVanguard = ResolvePerk(dh, "LC_TraitVanguard", 0x00000A94, kLuminaClasses);

        struct MatSpec
        {
            MaterialKind kind;
            std::string_view heavyEdid;
            RE::FormID heavyId;
            std::string_view lightEdid;
            RE::FormID lightId;
        };

        constexpr std::array<MatSpec, kMaterialCount> kMatSpecs{ {
            { MaterialKind::kBlades, "SF_K_MaterialMasteryBladesHeavy", 0x001EF10B, "SF_K_MaterialMasteryBladesLight", 0x001EF10C },
            { MaterialKind::kBonemold, "SF_K_MaterialMasteryBonemoldHeavy", 0x0039EDC1, "SF_K_MaterialMasteryBonemoldLight", 0x0039EDC2 },
            { MaterialKind::kChitin, "SF_K_MaterialMasteryChitinHeavy", 0x0039EDC3, "SF_K_MaterialMasteryChitinLight", 0x0039EDC4 },
            { MaterialKind::kDaedric, "SF_K_MaterialMasteryDaedricHeavy", 0x001EF103, "SF_K_MaterialMasteryDaedricLight", 0x001EF104 },
            { MaterialKind::kDawnguard, "SF_K_MaterialMasteryDawnguardHeavy", 0x0006B8BC, "SF_K_MaterialMasteryDawnguardLight", 0x0006B8BB },
            { MaterialKind::kDragon, "SF_K_MaterialMasteryDragonHeavy", 0x0039EDBD, "SF_K_MaterialMasteryDragonLight", 0x0039EDBE },
            { MaterialKind::kDwarven, "SF_K_MaterialMasteryDwarvenHeavy", 0x001EF109, "SF_K_MaterialMasteryDwarvenLight", 0x001EF10A },
            { MaterialKind::kEbony, "SF_K_MaterialMasteryEbonyHeavy", 0x001EF105, "SF_K_MaterialMasteryEbonyLight", 0x001EF106 },
            { MaterialKind::kElven, "SF_K_MaterialMasteryElvenHeavy", 0x001EF10D, "SF_K_MaterialMasteryElvenLight", 0x001EF10E },
            { MaterialKind::kFalmer, "SF_K_MaterialMasteryFalmerHeavy", 0x001EF0FE, "SF_K_MaterialMasteryFalmerLight", 0x001EF0FD },
            { MaterialKind::kForsworn, "SF_K_MaterialMasteryForswornHeavy", 0x001F4214, "SF_K_MaterialMasteryForswornLight", 0x001F4215 },
            { MaterialKind::kFur, "SF_K_MaterialMasteryFurHeavy", 0x001F9322, "SF_K_MaterialMasteryFurLight", 0x001F9323 },
            { MaterialKind::kGlass, "SF_K_MaterialMasteryGlassHeavy", 0x001F4216, "SF_K_MaterialMasteryGlassLight", 0x001F4217 },
            { MaterialKind::kHide, "SF_K_MaterialMasteryHideHeavy", 0x001F931E, "SF_K_MaterialMasteryHideLight", 0x001F931F },
            { MaterialKind::kIron, "SF_K_MaterialMasteryIronHeavy", 0x001F421C, "SF_K_MaterialMasteryIronLight", 0x001F421D },
            { MaterialKind::kLeather, "SF_K_MaterialMasteryLeatherHeavy", 0x001F9320, "SF_K_MaterialMasteryLeatherLight", 0x001F9321 },
            { MaterialKind::kNordic, "SF_K_MaterialMasteryNordicHeavy", 0x001F421A, "SF_K_MaterialMasteryNordicLight", 0x001F421B },
            { MaterialKind::kOrcish, "SF_K_MaterialMasteryOrcishHeavy", 0x001EF107, "SF_K_MaterialMasteryOrcishLight", 0x001EF108 },
            { MaterialKind::kScaled, "SF_K_MaterialMasteryScaledHeavy", 0x001EF110, "SF_K_MaterialMasteryScaledLight", 0x001EF10F },
            { MaterialKind::kStalhrim, "SF_K_MaterialMasteryStalhrimHeavy", 0x0039EDBF, "SF_K_MaterialMasteryStalhrimLight", 0x0039EDC0 },
            { MaterialKind::kSteel, "SF_K_MaterialMasterySteelHeavy", 0x001F4218, "SF_K_MaterialMasterySteelLight", 0x001F4219 },
            { MaterialKind::kStormcloak, "SF_K_MaterialMasteryStormcloakHeavy", 0x001EF111, "SF_K_MaterialMasteryStormcloakLight", 0x001EF113 },
            { MaterialKind::kVampire, "SF_K_MaterialMasteryVampireHeavy", 0x001EF102, "SF_K_MaterialMasteryVampireLight", 0x001EF101 },
            { MaterialKind::kStealth, "", 0, "SF_K_MaterialMasteryStealthLight", 0x001F933C },
        } };

        std::size_t matResolved = 0;
        for (const auto& spec : kMatSpecs) {
            const auto idx = static_cast<std::size_t>(spec.kind);
            if (!spec.heavyEdid.empty()) {
                g_forms.kwHeavyMaterial[idx] = ResolveKeyword(dh, spec.heavyEdid, spec.heavyId, kPoE);
                if (g_forms.kwHeavyMaterial[idx]) {
                    ++matResolved;
                }
            }
            if (!spec.lightEdid.empty()) {
                g_forms.kwLightMaterial[idx] = ResolveKeyword(dh, spec.lightEdid, spec.lightId, kPoE);
                if (g_forms.kwLightMaterial[idx]) {
                    ++matResolved;
                }
            }
        }

        logger::info("Forms::ResolveAll: resolved {} Material Mastery keywords.", matResolved);
    }

    const Registry& Get() noexcept
    {
        return g_forms;
    }
}
