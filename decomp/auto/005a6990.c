#include "../decomp.h"

GAME_FN(0x5a6990, CDECLCALL, uint32_t, Standby_NightmareWheel, (uint32_t param_1)) {
    uint32_t g = Duel_ListState;
    if ((g & 0x7f00) >= 0x500)
        return 1;
    for (;;) {
        uint32_t slot = ((g >> 8) & 0x7f) + 5;
        uint32_t side = param_1 & 1;
        uint32_t val = *(uint32_t *)(ADDR(Place_Card) + slot * 0x90 + side * 0xD44) & 0xfff;
        if (CALL(Place_HasActive, param_1, slot, 0x58b) != 0) {
            uint32_t u = CALL(Place_AttachedTo, param_1, slot) & 0xffff;
            if (u != 0xffff) {
                CALL(Event_ShowEffect, param_1, val, slot);
                CALL(Player_TakeDamage, u & 0xff, 0x1f4);
                uint32_t gp = Duel_ListState;
                uint32_t m = (((gp & 0xff00) + 0x100) ^ gp) & 0x7f00;
                Duel_ListState = gp ^ m;
                return 0;
            }
        }
        uint32_t gp = Duel_ListState;
        uint32_t m = (((gp & 0xff00) + 0x100) ^ gp) & 0x7f00;
        Duel_ListState = gp ^ m;
        g = Duel_ListState;
        if ((g & 0x7f00) >= 0x500)
            return 1;
    }
}
