#include "../decomp.h"

/* asks the player about an effect up to a558b4 times; returns the next step, 0 when done */
GAME_FN(0x589030, CDECLCALL, uint16_t, Effect_589030, (uint8_t *card, uint32_t target)) {
#define STATE GAME_VAR(uint16_t, Ask_RunStep)
    uint32_t me = card[6] & 1;
    if (card[4] & 4) return 0;
    switch (STATE & 0xff) {
    case 0x80:
        STATE = (STATE & 0xff) | 0x300;
        if (!(GAME_VAR(uint8_t, Duel_Seats) >> 1 & 3 & 1 << me)) CALL(Dialog_SetText, 0x29);
        return 0x7d;
    case 0x7f:
        if (STATE >> 8 == 0 || CALL(sub_580de0, card, target, 0) == 0) return 0;
        if (GAME_VAR(uint8_t, Duel_Seats) >> 1 & 3 & 1 << me) {
            GAME_VAR(uint16_t, Dialog_Answer) = 0;
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x28);
        CALL(Dialog_SetKind, 1, 0);
        return 0x7e;
    case 0x7e:
        return GAME_VAR(uint16_t, Dialog_Answer) != 0 ? 0x7d : 0;
    case 0x7d: {
        CALL(Question_Discard, me, 1, 1, 0);
        uint32_t left = STATE;
        STATE = ((left & 0xff00) - 1) ^ (uint8_t)~left;
        return 0x7f;
    }
    }
    return 0;
}
