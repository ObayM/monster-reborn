#include "../decomp.h"

/* resets a holder: frees the old object if one was held, then allocates and constructs a new one */
GAME_FN(0x55bfa0, THISCALL, void, WipeCosines_Create, (uint8_t *holder)) {
    uint8_t had = holder[0];
    holder[0] = 0;
    if (had != 0) {
        uint32_t old = FIELD(uint32_t, holder, 4);
        FIELD(uint32_t, holder, 4) = 0;
        CALL(Mem_Free, old);
    } else {
        FIELD(uint32_t, holder, 4) = 0;
    }
    uint32_t obj = CALL(Mem_Alloc, 1);
    if (obj != 0) {
        obj = CALL(Cosines_Init, obj);
    }
    FIELD(uint32_t, holder, 4) = obj;
    holder[0] = 1;
}
