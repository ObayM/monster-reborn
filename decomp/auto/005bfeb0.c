#include "../types/duel.h"

/* the whole 32 bits, so that the word just written is read again */
#define SEATS_NOW GAME_VAR(uint32_t, ADDR(Duel_Seats))

/* Decides who sits where and whether the computer plays, then resets the duel. */
GAME_FN(0x5bfeb0, THISCALL, uint32_t, Duel_Init, (uint32_t self, uint32_t viewer, uint32_t first, uint32_t seed)) {
    CALL(Rand_SetSeed, seed);
    SEATS_NOW = 0;
    Duel_PrevInput = 0;
    Input_Pressed = 0;
    Input_Held = 0;
    uint16_t word = (uint16_t)((first & 1) << 3);       /* DuelSeats.first */
    SEATS.word = word;
    word ^= (uint16_t)(viewer & 1);                     /* DuelSeats.viewer */
    SEATS.word = word;

    uint32_t seats = SEATS_NOW;
    uint32_t computer = (1u << (1 - (seats & 1))) & 3;
    word = (uint16_t)((seats & 0xfff9) | (computer << 1));
    SEATS.word = word;
    if ((int32_t)Duel_Version < 1000) {
        word = (uint16_t)((SEATS_NOW & 0xfffd) | 4);    /* computer = 2 */
        SEATS.word = word;
    }

    switch (Duel_Mode) {
    case MODE_DUEL:
    case MODE_MATCH:
        word &= 0xfe7f;                                 /* replay = 0 */
        SEATS.word = word;
        break;
    case MODE_NETWORK:
        word &= 0xfe79;                                 /* computer = 0, replay = 0 */
        SEATS.word = word;
        break;
    case MODE_REPLAY:
    case 5:
    case 6:
        SEATS.word = (uint16_t)((SEATS_NOW & 0xfeff) | 0x80);   /* replay = 1 */
        break;
    case MODE_DEMO:
        SEATS.word = (uint16_t)((SEATS_NOW & 0xfe7f) | 6);      /* computer = 3, replay = 0 */
        break;
    }

    CALL(Duel_Reset);
    if (Duel_Mode == MODE_REPLAY && CALL(GameKeys_IsShiftHeld))
        SEATS.viewer ^= 1;
    return self;
}
