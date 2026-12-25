#include "../decomp.h"

/* destroys each 0x10-byte element in [begin,end) via its vtable[0](0), then sets end = begin (vector clear) */
GAME_FN(0x4a9ae0, THISCALL, void, Vector_ClearSharedRefs, (uint32_t self)) {
    uint32_t begin = FIELD(uint32_t, self, 4);
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t p;
    for (p = begin; p != end; p += 0x10) {
        uint32_t vt = FIELD(uint32_t, p, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0), p, 0);
    }
    FIELD(uint32_t, self, 8) = begin;
}
