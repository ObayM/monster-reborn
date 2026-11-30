#include "../decomp.h"

/* calls helper on this->8 with a stack-local 4-dword object, then relinks the object's neighbours (or destroys it if it points at itself) */
GAME_FN(0x41e990, THISCALL, void, sub_41e990_41e990, (void *self, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5)) {
    uint32_t loc[4];
    loc[0] = p2;
    loc[1] = p3;
    loc[2] = p4;
    loc[3] = p5;
    CALL_THIS(0x41ea20, self, FIELD(uint32_t, self, 8), 1, (uint32_t)(uintptr_t)loc);
    loc[0] = 0x5da440;
    if (loc[2] != 0) {
        if (loc[2] == (uint32_t)(uintptr_t)loc) {
            if (loc[1] != 0) {
                uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)loc[1], 0);
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0), (void *)(uintptr_t)loc[1], 1);
                return;
            }
        } else {
            FIELD(uint32_t, (void *)(uintptr_t)loc[2], 0xc) = loc[3];
            FIELD(uint32_t, (void *)(uintptr_t)loc[3], 8) = loc[2];
        }
    }
}
