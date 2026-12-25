#include "../types/duel.h"

/* destroys every spell and trap on the other side of the field */
GAME_FN(0x586850, CDECLCALL, uint16_t, Run_HarpiesFeatherDuster, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return 0;

    /* 0x7e0 are the spell and trap places, shifted over to the other player's side */
    uint32_t shift = (0x10 - effect->player * 0x10) & 31;
    CALL(Field_DestroyBy, effect, 0x7e0 << shift);
    return 0x7f;
}
