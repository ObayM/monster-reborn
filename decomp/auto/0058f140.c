#include "../cards.h"

/* turns a spell or an attack on another monster, whichever it was used against */
GAME_FN(0x58f140, CDECLCALL, uint16_t, Run_Shift, (uint8_t *card, uint32_t link)) {
    if (card[4] & 4)
        return 0;

    switch (FIELD(uint16_t, card, 8)) {
    case 1:
        return CALL(Run_FairysHandMirror, card, link);
    case 2:
        return (GAME_VAR(uint8_t, ADDR(Duel_Flags)) & 3) == 2 ? CALL(Run_RedirectAttack, card, link) : 0;
    }
    return 0;
}
