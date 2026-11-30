#include "../decomp.h"

/* shared-ref destructor: last holder of the circular list destroys a vector-like object (16-byte elements) */
GAME_FN(0x45b760, THISCALL, void, SharedRef_Dtor_45b760, (uint32_t *self)) {
    uint32_t *next;
    self[0] = 0x5db478;
    next = (uint32_t *)self[2];
    if (next == NULL) {
        self[1] = 0;
        self[0] = 0x5da448;
        return;
    }
    if (next == self) {
        uint32_t obj = self[1];
        if (obj != 0) {
            uint32_t end = FIELD(uint32_t, obj, 8);
            uint32_t p = FIELD(uint32_t, obj, 4);
            while (p != end) {
                CALL_THIS(0x402850, p, 1);
                p += 0x10;
            }
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, obj, 4));
            FIELD(uint32_t, obj, 4) = 0;
            FIELD(uint32_t, obj, 8) = 0;
            FIELD(uint32_t, obj, 0xc) = 0;
            CALL_CDECL(0x54a2d0, obj);
        }
    } else {
        next[3] = self[3];
        FIELD(uint32_t, self[3], 8) = self[2];
    }
    self[3] = 0;
    self[2] = 0;
    self[1] = 0;
    self[0] = 0x5da448;
}
