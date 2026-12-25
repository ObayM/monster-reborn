#include "../decomp.h"

/* destructor-like routine: resets vtable, frees field at +4 under the CRT lock, releases lock */
GAME_FN(0x5c4f74, THISCALL, uint32_t, TypeInfo_Destruct, (uint8_t *self)) {
    uint32_t ptr;

    FIELD(uint32_t, self, 0) = ADDR(TypeInfo_Vtable);
    CALL(Crt_Lock, 0x1b);
    ptr = FIELD(uint32_t, self, 4);
    if (ptr != 0) {
        CALL(Crt_Free, ptr);
    }
    return CALL(Crt_Unlock, 0x1b);
}
