#include "PCH.h"

#include "Events.h"
#include "Forms.h"
#include "TooltipBuilder.h"
#include "Translator.h"
#include "logger.h"

namespace
{
    void OnSKSEMessage(SKSE::MessagingInterface::Message* a_msg)
    {
        if (!a_msg) {
            return;
        }
        switch (a_msg->type) {
        case SKSE::MessagingInterface::kDataLoaded:
            {
                Forms::ResolveAll();
                const auto loaded = Translator::LoadBaselineFile();
                const auto suppressed = Translator::SuppressLegacyStubKeys();
                Events::Register();
                logger::info(
                    "LuminaLoreBox ready: baseline={} keys, suppressed={} PoE stubs, PoE={}, CalibrePoE={}, LuminaClasses={}.",
                    loaded,
                    suppressed,
                    Forms::Get().hasPoE,
                    Forms::Get().hasCalibrePoE,
                    Forms::Get().hasLuminaClasses);
            }
            break;
        case SKSE::MessagingInterface::kPostLoadGame:
        case SKSE::MessagingInterface::kNewGame:
            Events::ResetOpenCount();
            Translator::SuppressLegacyStubKeys();
            TooltipBuilder::RefreshAll();
            break;
        default:
            break;
        }
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
    // Pass .log = false so SKSE::Init does not overwrite our spdlog file sink (CommonLibSSE-NG/include/SKSE/API.h:28).
    SKSE::Init(a_skse, { .log = false });
    SetupLog();

    if (auto* messaging = SKSE::GetMessagingInterface()) {
        messaging->RegisterListener(OnSKSEMessage);
    }

    return true;
}
