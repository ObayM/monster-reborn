#include "../cards.h"

/* destroys every spell and trap on the other side of the field */
GAME_FN(0x586850, CDECLCALL, uint16_t, Run_HarpiesFeatherDuster, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80) {
        return 0;
    }
    uint32_t shift = (0x10 - (effect->from & 1) * 0x10) & 31;
    CALL(Field_DestroyBy, effect, 0x7e0u << shift);
    return 0x7f;
}
