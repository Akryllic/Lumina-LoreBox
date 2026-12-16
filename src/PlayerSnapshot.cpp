#include "PCH.h"
#include "PlayerSnapshot.h"

#include <algorithm>
#include <cmath>

namespace
{
    [[nodiscard]] bool HasPerk(RE::PlayerCharacter* a_player, RE::BGSPerk* a_perk) noexcept
    {
        return a_player && a_perk && a_player->HasPerk(a_perk);
    }

    [[nodiscard]] int RankOf(RE::PlayerCharacter* a_player, RE::BGSPerk* a_rank1, RE::BGSPerk* a_rank2) noexcept
    {
        if (HasPerk(a_player, a_rank2)) {
            return 2;
        }
        if (HasPerk(a_player, a_rank1)) {
            return 1;
        }
        return 0;
    }

    [[nodiscard]] int ReadEffectiveMax(RE::PlayerCharacter* a_player, RE::ActorValue a_av) noexcept
    {
        if (!a_player) {
            return 0;
        }
        auto* avOwner = a_player->AsActorValueOwner();
        if (!avOwner) {
            return 0;
        }
        const float perm = avOwner->GetPermanentActorValue(a_av);
        const float temp = a_player->GetActorValueModifier(RE::ACTOR_VALUE_MODIFIER::kTemporary, a_av);
        return std::max(0, static_cast<int>(std::lround(perm + temp)));
    }

    [[nodiscard]] int ReadSkill(RE::PlayerCharacter* a_player, RE::ActorValue a_av) noexcept
    {
        if (!a_player) {
            return 0;
        }
        auto* avOwner = a_player->AsActorValueOwner();
        if (!avOwner) {
            return 0;
        }
        return std::max(0, static_cast<int>(std::lround(avOwner->GetActorValue(a_av))));
    }
}

namespace Snapshot
{
    PlayerState Capture()
    {
        PlayerState st{};
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            return st;
        }
        st.valid = true;

        const auto& f = Forms::Get();

        st.bladesman30 = HasPerk(player, f.perkBladesman30);
        st.bladesman60 = HasPerk(player, f.perkBladesman60);
        st.bladesman90 = HasPerk(player, f.perkBladesman90);
        st.hackAndSlash30 = HasPerk(player, f.perkHackAndSlash30);
        st.hackAndSlash60 = HasPerk(player, f.perkHackAndSlash60);
        st.hackAndSlash90 = HasPerk(player, f.perkHackAndSlash90);
        st.boneBreaker30 = HasPerk(player, f.perkBoneBreaker30);
        st.boneBreaker60 = HasPerk(player, f.perkBoneBreaker60);
        st.boneBreaker90 = HasPerk(player, f.perkBoneBreaker90);
        st.forceIt = HasPerk(player, f.perkForceIt);

        st.deepWounds30 = HasPerk(player, f.perkDeepWounds30);
        st.deepWounds60 = HasPerk(player, f.perkDeepWounds60);
        st.apexHunter = HasPerk(player, f.perkApexHunter);
        st.limbsplitter30 = HasPerk(player, f.perkLimbsplitter30);
        st.limbsplitter60 = HasPerk(player, f.perkLimbsplitter60);
        st.limbsplitter90 = HasPerk(player, f.perkLimbsplitter90);
        st.skullcrusher30 = HasPerk(player, f.perkSkullcrusher30);
        st.skullcrusher60 = HasPerk(player, f.perkSkullcrusher60);
        st.skullcrusher90 = HasPerk(player, f.perkSkullcrusher90);

        st.quickShotRank = RankOf(player, f.perkQuickShot1, f.perkQuickShot2);
        st.pointBlankRank = RankOf(player, f.perkPointBlank1, f.perkPointBlank2);
        st.mobility = HasPerk(player, f.perkMobility);
        st.trickShot = HasPerk(player, f.perkTrickShot);
        st.masterRanger = HasPerk(player, f.perkMasterRanger);
        st.bullseyeRank = RankOf(player, f.perkBullseye1, f.perkBullseye2);
        st.longDrawRank = RankOf(player, f.perkLongDraw1, f.perkLongDraw2);
        st.sniperRank = RankOf(player, f.perkSniper1, f.perkSniper2);
        st.powerShot = HasPerk(player, f.perkPowerShot);
        st.trophyHunter = HasPerk(player, f.perkTrophyHunter);
        st.pinpointRank = RankOf(player, f.perkPinpoint1, f.perkPinpoint2);
        st.arbalester = HasPerk(player, f.perkArbalester);
        st.advancedBolts = HasPerk(player, f.perkAdvancedBolts);
        st.luckyArrow = HasPerk(player, f.perkLuckyArrow);

        st.heavyMaterialMastery = HasPerk(player, f.perkHeavyMaterialMastery);
        st.lightMaterialMastery = HasPerk(player, f.perkLightMaterialMastery);
        st.phalanxRank = RankOf(player, f.perkPhalanx1, f.perkPhalanx2);
        st.conductivity = HasPerk(player, f.perkConductivity);
        st.fistsOfSteel = HasPerk(player, f.perkFistsOfSteel);
        st.heavyBlows = HasPerk(player, f.perkHeavyBlows);
        st.spikedKnuckles = HasPerk(player, f.perkSpikedKnuckles);
        st.haymaker = HasPerk(player, f.perkHaymaker);
        st.wayOfTheMonk = HasPerk(player, f.perkWayOfTheMonk);
        st.sparringPractice = HasPerk(player, f.perkSparringPractice);
        st.drunkenMonkey = HasPerk(player, f.perkDrunkenMonkey);
        st.fistsOfDragon = HasPerk(player, f.perkFistsOfDragon);
        st.bulwark = HasPerk(player, f.perkBulwark);
        st.swordBreaker = HasPerk(player, f.perkSwordBreaker);
        st.battleRushRank = RankOf(player, f.perkBattleRush1, f.perkBattleRush2);
        st.sovereign = HasPerk(player, f.perkSovereign);
        st.monarch = HasPerk(player, f.perkMonarch);
        st.outlaw = HasPerk(player, f.perkOutlaw);
        st.disguiseRank = RankOf(player, f.perkDisguise1, f.perkDisguise2);

        st.skirmishersTarge = HasPerk(player, f.perkSkirmishersTarge);
        st.arcaneDischarge = HasPerk(player, f.perkArcaneDischarge);
        st.mirrorWall = HasPerk(player, f.perkMirrorWall);
        st.batteringRam = HasPerk(player, f.perkBatteringRam);
        st.shieldCharge = HasPerk(player, f.perkShieldCharge);
        st.ironBull = HasPerk(player, f.perkIronBull);
        st.spellAegisRank = RankOf(player, f.perkSpellAegis1, f.perkSpellAegis2);
        st.deflectArrows = HasPerk(player, f.perkDeflectArrows);
        st.rebound = HasPerk(player, f.perkRebound);
        st.conditioning = HasPerk(player, f.perkConditioning);
        st.unhindered = HasPerk(player, f.perkUnhindered);

        st.lithomancy = HasPerk(player, f.perkLithomancy);
        st.mysticWeave = HasPerk(player, f.perkMysticWeave);
        st.tailor = HasPerk(player, f.perkTailor);
        st.staffChannelingRank = RankOf(player, f.perkStaffChanneling1, f.perkStaffChanneling2);
        st.dragonbloodMasterwork = HasPerk(player, f.perkDragonbloodMasterwork);
        st.apprenticeSmithing = HasPerk(player, f.perkApprenticeSmithing);
        st.mysticBinding = HasPerk(player, f.perkMysticBinding);
        st.soulStealer = HasPerk(player, f.perkSoulStealer);
        st.oblivionBinding = HasPerk(player, f.perkOblivionBinding);
        st.arcaneStrike = HasPerk(player, f.perkArcaneStrike);
        st.thirstyBlade = HasPerk(player, f.perkThirstyBlade);

        st.classSkirmisher = HasPerk(player, f.perkClassSkirmisher);
        st.classDeadeye = HasPerk(player, f.perkClassDeadeye);
        st.classWitcher = HasPerk(player, f.perkClassWitcher);
        st.classReaver = HasPerk(player, f.perkClassReaver);
        st.traitDwemercraft = HasPerk(player, f.perkTraitDwemercraft);
        st.traitAedricRespite = HasPerk(player, f.perkTraitAedricRespite);
        st.traitSoulbound = HasPerk(player, f.perkTraitSoulbound);
        st.traitDuelist = HasPerk(player, f.perkTraitDuelist);
        st.traitBastion = HasPerk(player, f.perkTraitBastion);
        st.traitVanguard = HasPerk(player, f.perkTraitVanguard);

        st.maxStamina = ReadEffectiveMax(player, RE::ActorValue::kStamina);
        st.skillEnchanting = ReadSkill(player, RE::ActorValue::kEnchanting);
        st.skillAlteration = ReadSkill(player, RE::ActorValue::kAlteration);
        st.skillConjuration = ReadSkill(player, RE::ActorValue::kConjuration);
        st.skillDestruction = ReadSkill(player, RE::ActorValue::kDestruction);
        st.skillIllusion = ReadSkill(player, RE::ActorValue::kIllusion);
        st.skillRestoration = ReadSkill(player, RE::ActorValue::kRestoration);

        // Walk worn armor via GetInventoryChanges(true)->entryList to avoid GetInventory allocations (CommonLibSSE-NG/include/RE/I/InventoryChanges.h:102).
        if (auto* changes = player->GetInventoryChanges(true); changes && changes->entryList) {
            for (const auto* entry : *changes->entryList) {
                if (!entry || !entry->object || !entry->IsWorn()) {
                    continue;
                }
                const auto* armor = entry->object->As<RE::TESObjectARMO>();
                if (!armor) {
                    continue;
                }
                for (std::size_t i = 0; i < Forms::kMaterialCount; ++i) {
                    if (f.kwHeavyMaterial[i] && armor->HasKeyword(f.kwHeavyMaterial[i])) {
                        if (st.wornHeavy[i] < 4) {
                            ++st.wornHeavy[i];
                        }
                    }
                    if (f.kwLightMaterial[i] && armor->HasKeyword(f.kwLightMaterial[i])) {
                        if (st.wornLight[i] < 4) {
                            ++st.wornLight[i];
                        }
                    }
                }
            }
        }

        return st;
    }
}
