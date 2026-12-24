#include "../decomp.h"

/* releases one reference counted byte stored just before a string buffer, freeing it at zero/0xff */
GAME_FN(0x492cd0, STDCALL, uint32_t, String_ReleaseRef_492cd0, (uint32_t a1, uint8_t *p, uint32_t a3, uint32_t a4)) {
    if (p != NULL) {
        uint8_t v = *(uint8_t *)(p - 1);
        if (v != 0 && v != 0xff) {
            *(uint8_t *)(p - 1) = (uint8_t)(v - 1);
            return 0;
        }
        CALL_CDECL(0x54a2d0, p - 1);
    }
    return 0;
}
