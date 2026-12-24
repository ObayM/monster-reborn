#include "../decomp.h"

/* asks the player about an effect up to a558b4 times; returns the next step, 0 when done */
GAME_FN(0x589030, CDECLCALL, uint16_t, Effect_589030, (uint8_t *card, uint32_t target)) {
#define STATE GAME_VAR(uint16_t, 0xa55c8a)
    uint32_t me = card[6] & 1;
    if (card[4] & 4) return 0;
    switch (STATE & 0xff) {
    case 0x80:
        STATE = (STATE & 0xff) | 0x300;
        if (!(GAME_VAR(uint8_t, 0xa54e5c) >> 1 & 3 & 1 << me)) CALL_CDECL(0x5bf800, 0x29);
        return 0x7d;
    case 0x7f:
        if (STATE >> 8 == 0 || CALL_CDECL(0x580de0, card, target, 0) == 0) return 0;
        if (GAME_VAR(uint8_t, 0xa54e5c) >> 1 & 3 & 1 << me) {
            GAME_VAR(uint16_t, 0xa558b4) = 0;
            return 0x7e;
        }
        CALL_CDECL(0x5bf800, 0x28);
        CALL_CDECL(0x5bf9a0, 1, 0);
        return 0x7e;
    case 0x7e:
        return GAME_VAR(uint16_t, 0xa558b4) != 0 ? 0x7d : 0;
    case 0x7d: {
        CALL_CDECL(0x5bcdc0, me, 1, 1, 0);
        uint32_t left = STATE;
        STATE = ((left & 0xff00) - 1) ^ (uint8_t)~left;
        return 0x7f;
    }
    }
    return 0;
}
