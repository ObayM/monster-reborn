#include "../cards.h"

/* Cheerful Coffin: its user may discard up to three Monster cards from their hand */

/* how far running the card has got: the step in the low byte, how many more discards are allowed above it */
#define ASK_STATE GAME_VAR(uint16_t, ADDR(Ask_RunStep))

GAME_FN(0x589030, CDECLCALL, uint16_t, Run_CheerfulCoffin, (Effect *effect, uint32_t target)) {
    uint32_t player = FIELD(uint8_t, effect, 6) & 1;    /* the player using it */
    if (effect->negated) return 0;
    switch (ASK_STATE & 0xff) {
    case 0x80:
        ASK_STATE = (ASK_STATE & 0xff) | 0x300;     /* up to three cards */
        if (!COMPUTER(player)) SHOW(0x29);
        return 0x7d;
    case 0x7f:
        if (ASK_STATE >> 8 == 0 || CALL(CanUse_CheerfulCoffin, effect, target, 0) == 0) return 0;
        if (COMPUTER(player)) {
            Dialog_Answer = 0;
            return 0x7e;
        }
        SHOW(0x28);
        YES_OR_NO(1, 0);
        return 0x7e;
    case 0x7e:
        return Dialog_Answer != 0 ? 0x7d : 0;
    case 0x7d: {
        CALL(Question_Discard, player, 1, 1, 0);
        uint32_t step = ASK_STATE;
        ASK_STATE = ((step & 0xff00) - 1) ^ (uint8_t)~step;     /* one card less to go */
        return 0x7f;
    }
    }
    return 0;
}
