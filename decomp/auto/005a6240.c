#include "../decomp.h"

GAME_FN(0x5a6240, CDECLCALL, uint32_t, Standby_Granadora, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
    uint32_t side_offset;
    uint32_t slot;
    uint32_t ebx;
    uint32_t edi;
    uint32_t r;
    uint32_t ecx;

    if ((g & 0x7f00) > 0x400)
        return 1;

    side_offset = (param_1 & 1) * 0xd44;

    for (;;) {
        slot = (g >> 8) & 0x7f;
        ebx = slot * 0x90 + side_offset;
        edi = (*(uint32_t *)(Place_Card + ebx)) & 0xfff;

        r = CALL(Place_HasActive, param_1, slot, 0x59d);
        if (r != 0 && ((*(uint8_t *)(Place_Flags + ebx)) & 1) == 0) {
            CALL(Event_ShowEffect, param_1, edi, slot);
            CALL(Player_GainLife, param_1, 1000);

            g = GAME_VAR(uint32_t, Duel_ListState);
            ecx = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)ecx;
            return 0;
        }

        g = GAME_VAR(uint32_t, Duel_ListState);
        ecx = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)ecx;

        g = GAME_VAR(uint32_t, Duel_ListState);
        if ((g & 0x7f00) > 0x400)
            return 1;
    }
}
