#include "../cards.h"

/* Cheerful Coffin: its user may discard up to three Monster cards from their hand */
GAME_FN(0x589030, CDECLCALL, uint16_t, Run_CheerfulCoffin, (uint8_t *card, uint32_t target)) {
#define STATE GAME_VAR(uint16_t, ADDR(Ask_RunStep))
    uint32_t me = card[6] & 1;
    if (card[4] & 4) return 0;
    switch (STATE & 0xff) {
    case 0x80:
        STATE = (STATE & 0xff) | 0x300;
        if (!COMPUTER(me)) SHOW(0x29);
        return 0x7d;
    case 0x7f:
        if (STATE >> 8 == 0 || CALL(CanUse_CheerfulCoffin, card, target, 0) == 0) return 0;
        if (COMPUTER(me)) {
            Dialog_Answer = 0;
            return 0x7e;
        }
        SHOW(0x28);
        YES_OR_NO(1, 0);
        return 0x7e;
    case 0x7e:
        return Dialog_Answer != 0 ? 0x7d : 0;
    case 0x7d: {
        CALL(Question_Discard, me, 1, 1, 0);
        uint32_t step = STATE;
        STATE = ((step & 0xff00) - 1) ^ (uint8_t)~step;     /* one card less to go */
        return 0x7f;
    }
    }
    return 0;
}
