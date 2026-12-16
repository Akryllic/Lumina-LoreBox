#include "PCH.h"
#include "Events.h"

#include <array>
#include <atomic>
#include <string_view>

#include "TooltipBuilder.h"
#include "Translator.h"

namespace
{
    constexpr std::array<std::string_view, 6> kWatchedMenus{
        "InventoryMenu",
        "ContainerMenu",
        "BarterMenu",
        "MagicMenu",
        "Crafting Menu",
        "GiftMenu",
    };

    std::atomic<int> g_openMenuCount{ 0 };

    [[nodiscard]] bool IsWatchedMenu(const RE::BSFixedString& a_name) noexcept
    {
        const std::string_view sv = a_name;
        for (const auto target : kWatchedMenus) {
            if (sv == target) {
                return true;
            }
        }
        return false;
    }

    class MenuSink final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
    {
    public:
        RE::BSEventNotifyControl ProcessEvent(
            const RE::MenuOpenCloseEvent* a_event,
            RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override
        {
            if (!a_event || !IsWatchedMenu(a_event->menuName)) {
                return RE::BSEventNotifyControl::kContinue;
            }
            if (a_event->opening) {
                g_openMenuCount.fetch_add(1, std::memory_order_relaxed);
                Translator::SuppressLegacyStubKeys();
                TooltipBuilder::RefreshAll();
            } else {
                const int prev = g_openMenuCount.fetch_sub(1, std::memory_order_relaxed);
                if (prev <= 0) {
                    g_openMenuCount.store(0, std::memory_order_relaxed);
                }
            }
            return RE::BSEventNotifyControl::kContinue;
        }
    };

    class EquipSink final : public RE::BSTEventSink<RE::TESEquipEvent>
    {
    public:
        RE::BSEventNotifyControl ProcessEvent(
            const RE::TESEquipEvent* a_event,
            RE::BSTEventSource<RE::TESEquipEvent>*) override
        {
            if (g_openMenuCount.load(std::memory_order_relaxed) <= 0 || !a_event) {
                return RE::BSEventNotifyControl::kContinue;
            }
            auto* player = RE::PlayerCharacter::GetSingleton();
            if (!player || a_event->actor.get() != player) {
                return RE::BSEventNotifyControl::kContinue;
            }
            TooltipBuilder::RefreshAll();
            return RE::BSEventNotifyControl::kContinue;
        }
    };
}

namespace Events
{
    void Register()
    {
        static MenuSink s_menuSink;
        static EquipSink s_equipSink;

        if (auto* ui = RE::UI::GetSingleton()) {
            ui->AddEventSink(&s_menuSink);
        }
        if (auto* holder = RE::ScriptEventSourceHolder::GetSingleton()) {
            holder->AddEventSink(&s_equipSink);
        }
        logger::info("Events: registered MenuOpenCloseEvent and menu-gated TESEquipEvent sinks.");
    }

    void ResetOpenCount() noexcept
    {
        g_openMenuCount.store(0, std::memory_order_relaxed);
    }
}
