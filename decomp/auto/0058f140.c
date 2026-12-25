#include "../types/duel.h"

/* turns a spell or an attack on another monster, whichever it was used against */
GAME_FN(0x58f140, CDECLCALL, uint16_t, Run_Shift, (Effect *effect, uint32_t link)) {
    if (effect->negated)
        return 0;

    switch (effect->targets[1]) {
    case LINK_EQUIP:
        return CALL(Run_FairysHandMirror, effect, link);
    case LINK_TARGET:
        /* an attack has been declared, and the damage isn't being worked out yet */
        return (GAME_VAR(uint8_t, ADDR(Duel_Flags)) & 3) == 2 ? CALL(Run_RedirectAttack, effect, link) : 0;
    }
    return 0;
}
