#include "../types/duel.h"

/* Decides who sits where and whether the computer plays, then resets the duel. */
GAME_FN(0x5bfeb0, THISCALL, uint32_t, Duel_Init, (uint32_t self, uint32_t viewer, uint32_t first, uint32_t seed)) {
    uint32_t seats, computer;
    uint16_t word;
    CALL(Rand_SetSeed, seed);
    GAME_VAR(uint32_t, ADDR(Duel_Seats)) = 0;
    GAME_VAR(uint32_t, 0xa54e50) = 0;
    Input_Pressed = 0;
    Input_Held = 0;
    word = (uint16_t)((first & 1) << 3);
    GAME_VAR(uint16_t, ADDR(Duel_Seats)) = word;
    word ^= (uint16_t)(viewer & 1);
    GAME_VAR(uint16_t, ADDR(Duel_Seats)) = word;
    seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    computer = (1u << ((1 - (seats & 1)) & 31)) & 3;
    word = (uint16_t)((seats & 0xfff9) | (computer << 1));
    GAME_VAR(uint16_t, ADDR(Duel_Seats)) = word;
    if (GAME_VAR(int32_t, ADDR(Duel_Version)) < 0x3e8) {
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        word = (uint16_t)((seats & 0xfffd) | 4);
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = word;
    }
    switch (Duel_Mode) {
    case MODE_DUEL:
    case MODE_MATCH:
        word &= 0xfe7f;
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = word;
        break;
    case MODE_NETWORK:
        word &= 0xfe79;
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = word;
        break;
    case MODE_REPLAY:
    case 5:
    case 6:
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = (uint16_t)((seats & 0xfeff) | 0x80);
        break;
    case MODE_DEMO:
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = (uint16_t)((seats & 0xfe7f) | 6);
        break;
    default:
        break;
    }
    CALL(Duel_Reset);
    if (Duel_Mode == MODE_REPLAY) {
        if (CALL(GameKeys_IsShiftHeld) != 0) {
            GAME_VAR(uint16_t, ADDR(Duel_Seats)) ^= 1;
        }
    }
    return self;
}
