#pragma once

#include <cstddef>
#include <string_view>

namespace Translator
{
    // Loads UTF-16 LE BOM baseline translations from Interface\Translations\LoreBox_Lumina_<lang>.txt on kDataLoaded.
    std::size_t LoadBaselineFile();

    // Suppresses Paths of Empyrean's 15 bare stub keys by mapping each matched key to itself so LoreBox.as skips them with zero blank lines.
    std::size_t SuppressLegacyStubKeys();

    // Inserts or updates one Scaleform translation key (UTF-8 input converted to wide BSFixedStringW); must run on the main thread.
    bool SetEntry(std::string_view a_keyUtf8, std::string_view a_valueUtf8);

    // Hides a Scaleform translation key by mapping it to itself so LoreBox.as skips its block with zero blank lines; must run on the main thread.
    bool EraseEntry(std::string_view a_keyUtf8);
}
