#include "PCH.h"
#include "Translator.h"

#include <Windows.h>
#include <array>
#include <atomic>
#include <cstdint>
#include <cwchar>
#include <string>
#include <vector>

namespace
{
    constexpr std::array<std::wstring_view, 15> kLegacyPoEStubKeysW{
        L"$LoreBox_WeapBladed1",
        L"$LoreBox_WeapBladed2",
        L"$LoreBox_WeapBladed3",
        L"$LoreBox_WeapBladed4",
        L"$LoreBox_WeapBladed5",
        L"$LoreBox_WeapPiercing1",
        L"$LoreBox_WeapPiercing2",
        L"$LoreBox_WeapPiercing3",
        L"$LoreBox_WeapPiercing4",
        L"$LoreBox_WeapPiercing5",
        L"$LoreBox_WeapCrushing1",
        L"$LoreBox_WeapCrushing2",
        L"$LoreBox_WeapCrushing3",
        L"$LoreBox_WeapCrushing4",
        L"$LoreBox_WeapCrushing5",
    };

    std::atomic<bool> g_allStubsSuppressed{ false };

    // Acquires the active GFxTranslator via GetStateAddRef with an explicit null guard because GFxStateBag::GetState releases unconditionally (CommonLibSSE-NG/include/RE/G/GFxStateBag.h:24-35, CommonLibSSE-NG/src/SKSE/Translation.cpp:46-48).
    [[nodiscard]] RE::BSScaleformTranslator* GetRawTranslator(RE::GPtr<RE::GFxTranslator>& a_guard)
    {
        auto* mgr = RE::BSScaleformManager::GetSingleton();
        if (!mgr) {
            return nullptr;
        }
        if (mgr->loader) {
            if (auto* raw = mgr->loader->GetStateAddRef<RE::GFxTranslator>(RE::GFxState::StateType::kTranslator)) {
                a_guard.reset(raw);
                raw->Release();
                if (auto* sf = skyrim_cast<RE::BSScaleformTranslator*>(a_guard.get())) {
                    return sf;
                }
            }
        }
        return mgr->translator;
    }

    [[nodiscard]] std::wstring Utf8ToWide(std::string_view a_utf8)
    {
        if (a_utf8.empty()) {
            return {};
        }
        const int needed = ::MultiByteToWideChar(
            CP_UTF8,
            0,
            a_utf8.data(),
            static_cast<int>(a_utf8.size()),
            nullptr,
            0);
        if (needed <= 0) {
            return {};
        }
        std::wstring out(static_cast<std::size_t>(needed), L'\0');
        ::MultiByteToWideChar(
            CP_UTF8,
            0,
            a_utf8.data(),
            static_cast<int>(a_utf8.size()),
            out.data(),
            needed);
        return out;
    }

    [[nodiscard]] std::size_t ParseUtf16TranslationStream(RE::BSResourceNiBinaryStream& a_stream, RE::BSScaleformTranslator* a_translator)
    {
        if (!a_stream.stream) {
            return 0;
        }

        // Read the UTF-16 LE BOM and body through BSResource::Stream::DoRead (CommonLibSSE-NG/src/SKSE/Translation.cpp:71-78).
        std::uint16_t bom = 0;
        std::uint64_t bytesRead = 0;
        a_stream.stream->DoRead(&bom, sizeof(bom), bytesRead);
        if (bytesRead != sizeof(bom) || bom != 0xFEFF) {
            logger::warn("Translator: baseline file missing UTF-16 LE BOM (0xFF 0xFE).");
            return 0;
        }

        std::vector<wchar_t> chars;
        std::array<wchar_t, 2048> chunk{};
        for (;;) {
            std::uint64_t n = 0;
            a_stream.stream->DoRead(chunk.data(), static_cast<std::uint64_t>(chunk.size() * sizeof(wchar_t)), n);
            if (n < sizeof(wchar_t)) {
                break;
            }
            const auto count = static_cast<std::size_t>(n / sizeof(wchar_t));
            chars.insert(chars.end(), chunk.begin(), chunk.begin() + static_cast<std::ptrdiff_t>(count));
        }

        // Split UTF-16 lines on LF and key/value on the first tab, matching SKSE's translation loader (ianpatt/skse64/skse64/Translation.cpp:42-79).
        std::size_t inserted = 0;
        std::size_t pos = 0;
        while (pos < chars.size()) {
            std::size_t end = pos;
            while (end < chars.size() && chars[end] != L'\n') {
                ++end;
            }
            std::size_t lineLen = end - pos;
            if (lineLen > 0 && chars[pos + lineLen - 1] == L'\r') {
                --lineLen;
            }
            if (lineLen >= 4 && chars[pos] == L'$') {
                std::size_t tab = lineLen;
                for (std::size_t i = 0; i < lineLen; ++i) {
                    if (chars[pos + i] == L'\t') {
                        tab = i;
                        break;
                    }
                }
                if (tab >= 2 && tab + 1 < lineLen) {
                    const std::wstring key(&chars[pos], tab);
                    const std::wstring val(&chars[pos + tab + 1], lineLen - tab - 1);
                    a_translator->translator.translationMap.insert_or_assign(
                        RE::BSFixedStringW(key.c_str()),
                        RE::BSFixedStringW(val.c_str()));
                    ++inserted;
                }
            }
            pos = end + 1;
        }
        return inserted;
    }
    // Constructs a fresh BSResourceNiBinaryStream per path because the engine class owns a raw buffer pointer and is non-copy-assignable (CommonLibSSE-NG/include/RE/B/BSResourceNiBinaryStream.h:26-47).
    [[nodiscard]] bool TryLoadTranslationFile(const std::string& a_path, RE::BSScaleformTranslator* a_translator, std::size_t& a_outCount)
    {
        RE::BSResourceNiBinaryStream stream(a_path);
        if (!stream.good()) {
            return false;
        }
        a_outCount = ParseUtf16TranslationStream(stream, a_translator);
        logger::info("Translator: loaded {} baseline strings from {}.", a_outCount, a_path);
        return true;
    }
}

namespace Translator
{
    std::size_t LoadBaselineFile()
    {
        RE::GPtr<RE::GFxTranslator> guard;
        auto* translator = GetRawTranslator(guard);
        if (!translator) {
            logger::warn("Translator::LoadBaselineFile: BSScaleformTranslator unavailable.");
            return 0;
        }

        std::string lang = "ENGLISH";
        if (auto* setting = RE::GetINISetting("sLanguage:General"); setting && setting->GetType() == RE::Setting::Type::kString) {
            if (const char* s = setting->GetString(); s && s[0] != '\0') {
                lang = s;
            }
        }

        std::size_t count = 0;
        const std::string localizedPath = std::format("Interface\\Translations\\LoreBox_Lumina_{}.txt", lang);
        if (TryLoadTranslationFile(localizedPath, translator, count)) {
            return count;
        }
        if (_stricmp(lang.c_str(), "ENGLISH") != 0) {
            const std::string fallbackPath = "Interface\\Translations\\LoreBox_Lumina_ENGLISH.txt";
            if (TryLoadTranslationFile(fallbackPath, translator, count)) {
                return count;
            }
        }
        logger::warn("Translator::LoadBaselineFile: {} not found.", localizedPath);
        return 0;
    }

    std::size_t SuppressLegacyStubKeys()
    {
        if (g_allStubsSuppressed.load(std::memory_order_relaxed)) {
            return kLegacyPoEStubKeysW.size();
        }

        RE::GPtr<RE::GFxTranslator> guard;
        auto* translator = GetRawTranslator(guard);
        if (!translator) {
            return 0;
        }

        // SKSE loads translation keys through BSScaleformTranslator::GetCachedString while BSFixedStringW constructs through ctor16, so direct hash lookup can miss keys inserted by SKSE (ianpatt/skse64/skse64/Translation.cpp:75-78, CommonLibSSE-NG/include/RE/B/BSFixedString.h:209,257).
        // Overwriting each matched stub value with its own key makes LoreBox.as skip it with zero blank lines and without mutating scatter-table chains (shazdeh/LoreBox/Fla/LoreBox.as:80-83).
        std::size_t matched = 0;
        std::size_t updated = 0;
        for (auto& [k, v] : translator->translator.translationMap) {
            const wchar_t* rawKey = k.c_str();
            if (!rawKey || rawKey[0] != L'$') {
                continue;
            }
            for (const auto target : kLegacyPoEStubKeysW) {
                if (_wcsicmp(rawKey, target.data()) == 0) {
                    ++matched;
                    const wchar_t* rawVal = v.c_str();
                    if (!rawVal || std::wcscmp(rawVal, rawKey) != 0) {
                        v = k;
                        ++updated;
                    }
                    break;
                }
            }
        }

        if (updated > 0) {
            logger::info(
                "Translator: suppressed {} PoE stub keys ({}/{} matched, mapSize={}).",
                updated,
                matched,
                kLegacyPoEStubKeysW.size(),
                translator->translator.translationMap.size());
        }
        if (matched >= kLegacyPoEStubKeysW.size()) {
            g_allStubsSuppressed.store(true, std::memory_order_relaxed);
        }
        return matched;
    }

    bool SetEntry(std::string_view a_keyUtf8, std::string_view a_valueUtf8)
    {
        RE::GPtr<RE::GFxTranslator> guard;
        auto* translator = GetRawTranslator(guard);
        if (!translator) {
            return false;
        }
        const auto keyW = Utf8ToWide(a_keyUtf8);
        const auto valW = Utf8ToWide(a_valueUtf8);
        if (keyW.empty()) {
            return false;
        }
        translator->translator.translationMap.insert_or_assign(
            RE::BSFixedStringW(keyW.c_str()),
            RE::BSFixedStringW(valW.c_str()));
        return true;
    }

    bool EraseEntry(std::string_view a_keyUtf8)
    {
        // Map hidden keys back to themselves so LoreBox.as skips them with zero blank lines and no hash-table chain deletion (shazdeh/LoreBox/Fla/LoreBox.as:80-83).
        return SetEntry(a_keyUtf8, a_keyUtf8);
    }
}
