#pragma once

namespace Events
{
    // Registers MenuOpenCloseEvent and menu-gated TESEquipEvent sinks once on kDataLoaded.
    void Register();

    // Resets the open-menu counter on save load or new game so interrupted menus never leave EquipSink armed.
    void ResetOpenCount() noexcept;
}
