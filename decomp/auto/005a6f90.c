#include "../decomp.h"

GAME_FN(0x5a6f90, CDECLCALL, uint32_t, Standby_Kiseitai, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
    if ((g & 0x7f00u) >= 0x500u) return 1u;

    uint32_t side = 1u - param_1;
    uint32_t off = (side & 1u) * 0xd44u;

    for (;;) {
        uint32_t slot = ((g >> 8) & 0x7fu) + 5u;
        uint32_t table_value = FIELD(uint32_t, (void *)Place_Card, slot * 0x90u + off) & 0xfffu;

        if (CALL(Place_HasActive, side, slot, 0x492u) != 0u) {
            uint32_t value = CALL(Place_AttachedTo, side, slot) & 0xffffu;
            uint32_t low = value & 0xffu;
            uint32_t high = (value >> 8) & 0xffu;

            if (value != 0xffffu) {
                uint32_t found = CALL(Place_FindLink, low, high, side, slot);
                uint32_t idx = found + high * 0x48u + (low & 1u) * 0x6a2u;
                uint8_t flag = FIELD(uint8_t, (void *)Place_LinkKind, idx * 2u);

                if ((flag & 0xfu) == 1u) {
                    CALL(Event_ShowEffect, side, table_value, slot);
                    uint32_t a = CALL(Monster_Attack, low, high);
                    uint32_t b = CALL(Half_RoundUp, a);
                    CALL(Player_GainLife, side, b);

                    uint32_t old = GAME_VAR(uint32_t, Duel_ListState);
                    uint32_t toggle = (((old & 0xff00u) + 0x100u) ^ old) & 0x7f00u;
                    GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)toggle;
                    return 0u;
                }
            }
        }

        uint32_t old = GAME_VAR(uint32_t, Duel_ListState);
        uint32_t toggle = (((old & 0xff00u) + 0x100u) ^ old) & 0x7f00u;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)toggle;

        g = GAME_VAR(uint32_t, Duel_ListState);
        if ((g & 0x7f00u) >= 0x500u) return 1u;
    }
}
