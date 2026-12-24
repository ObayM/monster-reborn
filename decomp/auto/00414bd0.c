#include "../decomp.h"

/* releases the object's string, scalar vector contents, and nested subobject state */
GAME_FN(0x414bd0, THISCALL, uint32_t, Obj_ResetSubobject_414bd0, (uint8_t *self)) {
    uint8_t *esi = self + 0x18;
    uint32_t p = *(uint32_t *)(self + 0x98);

    if (p != 0) {
        uint8_t *cnt = (uint8_t *)(p - 1);
        uint8_t c = *cnt;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, cnt);
        } else {
            *cnt = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(self + 0x98) = 0;
    *(uint32_t *)(self + 0x9c) = 0;
    *(uint32_t *)(self + 0xa0) = 0;

    *(uint32_t *)(esi + 0x0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    uint32_t old_begin = *(uint32_t *)(esi + 0x60);
    uint32_t cur_end = *(uint32_t *)(esi + 0x64);
    uint32_t i = old_begin;

    while (i != cur_end) {
        CALL_THIS(0x40f0a0, (uint8_t *)i, 0);
        i += 8;
    }

    *(uint32_t *)(esi + 0x64) = old_begin;

    i = *(uint32_t *)(esi + 0x60);
    while (i != old_begin) {
        CALL_THIS(0x40f0a0, (uint8_t *)i, 0);
        i += 8;
    }

    CALL_CDECL(0x54a2d0, *(uint32_t *)(esi + 0x60));

    *(uint32_t *)(esi + 0x60) = 0;
    *(uint32_t *)(esi + 0x64) = 0;
    *(uint32_t *)(esi + 0x68) = 0;

    CALL_THIS(0x549630, esi);
    return CALL_THIS(0x45cfe0, self);
}
