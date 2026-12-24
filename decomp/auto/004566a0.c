#include "../decomp.h"

/* destructor: restores vtable, releases globals when the last instance goes away, then destroys base */
GAME_FN(0x4566a0, THISCALL, uint32_t, sub_4566a0_4566a0, (uint32_t *self)) {
    self[0x1c / 4] = 0x5da888;
    int32_t v = GAME_VAR(int32_t, 0x5f2ff0) - 1;
    GAME_VAR(int32_t, 0x5f2ff0) = v;
    if (v == 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f2ff8);
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff8) = 0;
        }
        obj = GAME_VAR(uint32_t, 0x5f2ff4);
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f2ff4) = 0;
        }
    }
    return CALL_THIS(0x45cfe0, self);
}
