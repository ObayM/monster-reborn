#include "../decomp.h"

/* mode-dependent handler: returns a 16-bit status (0, 0x7e, 0x7f) and triggers side effects */
GAME_FN(0x584390, CDECLCALL, uint16_t, sub_584390, (uint32_t param_1)) {
    uint8_t *p = (uint8_t *)param_1;
    uint8_t mode = GAME_VAR(uint8_t, Ask_RunStep);

    if (mode == 0x7e) {
        uint32_t a = p[2] & 1;
        CALL(Deck_PutPickedOnTop, a);
        return 0;
    }
    if (mode == 0x7f) {
        uint32_t a = p[2] & 1;
        CALL(Selection_Open, a, 0xb, 0xaa, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        uint32_t a = (*(uint16_t *)(p + 2)) & 1;
        uint8_t flag = a ? GAME_VAR(uint8_t, 0xa56aad) : GAME_VAR(uint8_t, Player_DeckCount);
        if (flag != 0) {
            uint32_t t = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
            t = (t >> (a & 31)) & 1;
            if (t == 0) {
                CALL(Dialog_SetText, 0xf5);
                CALL(Dialog_SetKind, 0, 0);
                return 0x7f;
            }
        }
    }
    return 0;
}
