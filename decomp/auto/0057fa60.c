#include "../decomp.h"

/* checks whether FindCardSlot_569720 succeeds for slot kind 0x15b and a flag from byte 2 of the object */
GAME_FN(0x57fa60, CDECLCALL, uint32_t, HasCardSlot_57fa60, (uint32_t param_1)) {
    uint8_t *p = (uint8_t *)param_1;
    int32_t result = (int32_t)CALL(FindCardSlot_569720, 1u - (p[2] & 1u), 0x15b);
    return result >= 0 ? 1u : 0u;
}
