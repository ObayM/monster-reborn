#include "../decomp.h"

GAME_FN(0x5a6030, CDECLCALL, uint32_t, Standby_SkullArchfiend, (uint32_t param)) {
    uint32_t g;
    uint32_t slot;
    uint32_t value;
    uint32_t mask;
    uint32_t slot_base;

    g = GAME_VAR(uint32_t, Duel_ListState);
    if ((g & 0x7f00u) > 0x400u)
        return 1;

    slot_base = (param & 1u) * 0xd44u;

    for (;;) {
        g = GAME_VAR(uint32_t, Duel_ListState);
        slot = (g >> 8) & 0x7fu;

        value = FIELD(uint32_t, (void *)Place_Card, slot_base + slot * 0x90u) & 0xfffu;

        if (CALL(Place_HasActive, param, slot, 0x228u) != 0) {
            CALL(Event_ShowEffect, param, value, slot);
            CALL(Player_TakeDamage, param, 0x12cu);

            g = GAME_VAR(uint32_t, Duel_ListState);
            mask = ((g & 0xff00u) + 0x100u) ^ g;
            mask &= 0x7f00u;
            GAME_VAR(uint32_t, Duel_ListState) ^= mask;
            return 0;
        }

        g = GAME_VAR(uint32_t, Duel_ListState);
        mask = ((g & 0xff00u) + 0x100u) ^ g;
        mask &= 0x7f00u;
        GAME_VAR(uint32_t, Duel_ListState) ^= mask;

        g = GAME_VAR(uint32_t, Duel_ListState);
        if ((g & 0x7f00u) > 0x400u)
            return 1;
    }
}
