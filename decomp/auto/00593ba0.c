#include "../decomp.h"

/* dispatches to one of two handlers based on a configuration bit indexed by a flag in the object */
GAME_FN(0x593ba0, CDECLCALL, uint32_t, sub_593ba0, (void *obj, uint32_t arg)) {
    uint32_t selector = (((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3);
    uint32_t bit = ((uint8_t *)obj)[2] & 1;

    if ((selector >> bit) & 1) {
        return CALL(Cpu_AskTarget, obj, arg, 0x13f);
    }
    return CALL(sub_593440, obj, arg);
}
