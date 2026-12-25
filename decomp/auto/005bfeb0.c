#include "../decomp.h"

GAME_FN(0x5bfeb0, THISCALL, uint32_t, Duel_Init, (uint32_t self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t t, d;
    uint16_t v;
    CALL(Rand_SetSeed, c);
    GAME_VAR(uint32_t, ADDR(Duel_Seats)) = 0;
    GAME_VAR(uint32_t, 0xa54e50) = 0;
    Input_Pressed = 0;
    Input_Held = 0;
    v = (uint16_t)((b & 1) << 3);
    GAME_VAR(uint16_t, ADDR(Duel_Seats)) = v;
    v ^= (uint16_t)(a & 1);
    GAME_VAR(uint16_t, ADDR(Duel_Seats)) = v;
    t = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    d = (1u << ((1 - (t & 1)) & 31)) & 3;
    v = (uint16_t)(((t & 0xfff9) | (d << 1)));
    GAME_VAR(uint16_t, ADDR(Duel_Seats)) = v;
    if (GAME_VAR(int32_t, ADDR(Duel_Version)) < 0x3e8) {
        t = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        v = (uint16_t)(((t & 0xfffd) | 4));
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = v;
    }
    switch (Duel_Mode) {
    case 0:
    case 1:
        v &= 0xfe7f;
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = v;
        break;
    case 3:
        v &= 0xfe79;
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = v;
        break;
    case 4:
    case 5:
    case 6:
        t = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = (uint16_t)((t & 0xfeff) | 0x80);
        break;
    case 7:
        t = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = (uint16_t)((t & 0xfe7f) | 6);
        break;
    default:
        break;
    }
    CALL(Duel_Reset);
    if (Duel_Mode == 4) {
        if (CALL(GameKeys_IsShiftHeld) != 0) {
            GAME_VAR(uint16_t, ADDR(Duel_Seats)) ^= 1;
        }
    }
    return self;
}
