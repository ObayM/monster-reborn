#include "../decomp.h"

/* destructor-like routine: resets vtable, frees field at +4 under the CRT lock, releases lock */
GAME_FN(0x5c4f74, THISCALL, uint32_t, Buffer_Destroy_5c4f74, (uint8_t *self)) {
    uint32_t ptr;

    FIELD(uint32_t, self, 0) = 0x5ddd4c;
    CALL_CDECL(0x5c646e, 0x1b);
    ptr = FIELD(uint32_t, self, 4);
    if (ptr != 0) {
        CALL_CDECL(0x5c50aa, ptr);
    }
    return CALL_CDECL(0x5c64cf, 0x1b);
}
