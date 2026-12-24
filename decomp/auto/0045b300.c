#include "../decomp.h"

/* releases two reference-counted strings (refcount byte precedes each string) */
GAME_FN(0x45b300, STDCALL, uint32_t, sub_45b300, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9)) {
    if (a2 != 0) {
        uint8_t *p = (uint8_t *)a2;
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    if (a6 != 0) {
        uint8_t *p = (uint8_t *)a6;
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            p[-1] = (uint8_t)(c - 1);
            return 1;
        }
    }
    return 1;
}
