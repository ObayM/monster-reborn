#include "../decomp.h"

/* checks a global singleton, invokes its vtable slot 5 if present, then runs the teardown; returns true */
GAME_FN(0x5c19e0, CDECLCALL, uint8_t, Audio_StopMusic, (void)) {
    uint32_t obj = Music_Stream;
    if (obj != 0) {
        uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, (void *)obj, 0);
        CALL_THIS(vtbl[0x14 / 4], (void *)obj);
    }
    CALL(Audio_DeleteMusic);
    return 1;
}
