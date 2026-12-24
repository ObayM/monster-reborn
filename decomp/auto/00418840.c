#include "../decomp.h"

/* resets the vtable, drops a reference count and destroys two globals when it reaches zero */
GAME_FN(0x418840, THISCALL, uint32_t *, sub_418840, (uint32_t *self, uint32_t flags)) {
    uint32_t *obj;
    uint32_t count;

    self[0] = 0x005da888u;

    count = GAME_VAR(uint32_t, 0x5f2ff0) - 1u;
    GAME_VAR(uint32_t, 0x5f2ff0) = count;

    if (count == 0) {
        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }

        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }

    if ((flags & 1u) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }

    return self;
}
