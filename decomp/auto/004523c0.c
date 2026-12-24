#include "../decomp.h"

/* releases a refcounted string in +0xb8, resets fields and subobjects, then drops a global refcount */
GAME_FN(0x4523c0, THISCALL, uint32_t, sub_4523c0, (void *self)) {
    uint8_t *block = (uint8_t *)FIELD(uint32_t, self, 0xb8);
    if (block != 0) {
        uint8_t ref = block[-1];
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, block - 1);
        } else {
            block[-1] = (uint8_t)(ref - 1);
        }
    }

    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xbc) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;

    uint8_t *esi = (uint8_t *)self + 0x38;
    FIELD(uint32_t, esi, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    uint32_t last = FIELD(uint32_t, esi, 0x64);
    uint32_t first = FIELD(uint32_t, esi, 0x60);
    uint8_t *edi = esi + 0x5c;
    CALL_THIS(0x413950, edi, first, last);
    CALL_THIS(0x41cd70, edi);
    CALL_THIS(0x549630, esi);

    FIELD(uint32_t, self, 0x34) = 0x5da888;

    uint32_t count = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = count;
    if (count == 0) {
        uint8_t *obj = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            uint32_t *vtable = *(uint32_t **)obj;
            CALL_THIS(vtable[0x0d], obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        obj = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            uint32_t *vtable = *(uint32_t **)obj;
            CALL_THIS(vtable[0x0d], obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    return CALL_THIS(0x45cfe0, self);
}
