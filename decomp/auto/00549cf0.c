#include "../decomp.h"

/* assigns a value from FUN_0054a1d0(arg) into this->[4], releasing the old one with FUN_0054a2d0 if flagged */
GAME_FN(0x549cf0, THISCALL, void, ByteArray_Alloc, (uint8_t *self, uint32_t arg)) {
    uint8_t local_c[12];
    uint32_t v = CALL(Mem_Alloc, arg);
    int own = 1;
    if (self != local_c) {
        if (FIELD(uint32_t, self, 4) != 0 && FIELD(uint8_t, self, 8) != 0) {
            CALL(Mem_Free, FIELD(uint32_t, self, 4));
            FIELD(uint8_t, self, 8) = 0;
        }
        FIELD(uint32_t, self, 4) = v;
        FIELD(uint8_t, self, 8) = 1;
        own = 0;
    }
    if (v != 0 && own) {
        CALL(Mem_Free, v);
    }
}
