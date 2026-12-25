#include "../decomp.h"

/* Clears fields at 0x0c, 0x10, and 0x14 of the object referenced by ptr */
GAME_FN(0x5c0ee0, CDECLCALL, uint8_t, Sfx_ClearTimers, (void **ptr)) {
    void *obj = *ptr;
    if (!obj) {
        return 0;
    }
    FIELD(uint32_t, obj, 0x0c) = 0;
    FIELD(uint32_t, obj, 0x10) = 0;
    FIELD(uint32_t, obj, 0x14) = 0;
    return 1;
}
