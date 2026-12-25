#include "../decomp.h"

GAME_FN(0x5a6bb0, CDECLCALL, uint32_t, Standby_EyeOfTruth, (uint32_t param_1)) {
    uint32_t ebx, ebp, slot, edi, g, mask;
    g = GAME_VAR(uint32_t, Duel_ListState);
    if ((g & 0x7f00) >= 0x500)
        return 1;
    ebx = 1 - param_1;
    ebp = (ebx & 1) * 0xd44;
    for (;;) {
        g = GAME_VAR(uint32_t, Duel_ListState);
        slot = ((g >> 8) & 0x7f) + 5;
        edi = *(uint32_t *)((uint8_t *)Place_Card + slot * 0x90 + ebp) & 0xfff;
        if (CALL(Place_HasActive, ebx, slot, 0x445) != 0) {
            if (CALL(Hand_FindSpell, 1 - ebx) != 0xffffffffU) {
                CALL(Event_ShowEffect, ebx, edi, slot);
                CALL(Player_GainLife, 1 - ebx, 1000);
                g = GAME_VAR(uint32_t, Duel_ListState);
                mask = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)mask;
                return 0;
            }
        }
        g = GAME_VAR(uint32_t, Duel_ListState);
        mask = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)mask;
        if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) >= 0x500)
            return 1;
    }
}
