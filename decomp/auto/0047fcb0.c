#include "../decomp.h"

/* if the global flag is set, queries the 0x5f33e0 object (vtable slot 1) for two values, stores values derived from them and the two args into this, calls 0x5476c0 on this+0x54, then sets this+0x40 */
GAME_FN(0x47fcb0, THISCALL, void, sub_47fcb0, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t a, b;
    uint32_t obj;
    if (FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f2fb8), 0x1068) != 0) {
        obj = GAME_VAR(uint32_t, 0x5f33e0);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, &a, &b);
        FIELD(uint32_t, self, 0x44) = arg1 - a;
        FIELD(uint32_t, self, 0x50) = b;
        FIELD(uint32_t, self, 0x48) = arg2 - b;
        FIELD(uint32_t, self, 0x4c) = a;
        CALL_THIS(0x5476c0, self + 0x54, 0, 0x80, 6);
        FIELD(uint8_t, self, 0x40) = 1;
    }
}
