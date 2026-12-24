#include "../decomp.h"

/* scalar deleting destructor: resets vtable, releases global refcount, optionally frees object */
GAME_FN(0x413ec0, THISCALL, uint32_t *, sub_413ec0, (uint32_t *self, uint32_t flags)) {
    uint32_t count;

    self[0] = 0x5da720;

    count = GAME_VAR(uint32_t, 0x5f33e8) - 1;
    GAME_VAR(uint32_t, 0x5f33e8) = count;
    if (count == 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33ec);
        if (obj != 0) {
            uint32_t vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }

    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }

    return self;
}
