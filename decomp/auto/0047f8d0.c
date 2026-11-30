#include "../decomp.h"

/* Reallocates the buffer at this+4 to hold n 32-bit elements (n*4 bytes) and marks it as owned (this+8 = 1) */
GAME_FN(0x47f8d0, THISCALL, void, Buffer_Realloc_47f8d0, (uint8_t *self, int32_t n)) {
    uint8_t local_c[12];
    uint32_t p = CALL_CDECL(0x54a1d0, (uint32_t)(n * 4));
    int freeNew = 1;
    if (self != local_c) {
        if (FIELD(uint32_t, self, 4) != 0 && FIELD(uint8_t, self, 8) != 0) {
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 4));
            FIELD(uint8_t, self, 8) = 0;
        }
        FIELD(uint32_t, self, 4) = p;
        FIELD(uint8_t, self, 8) = 1;
        freeNew = 0;
    }
    if (p != 0 && freeNew) {
        CALL_CDECL(0x54a2d0, p);
    }
}
