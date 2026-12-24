#include "../decomp.h"

/* destructor: resets vtable at +0x10, drops a global refcount and frees two shared objects when it reaches zero, then calls base destructor */
GAME_FN(0x464b50, THISCALL, uint32_t, sub_464b50_464b50, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x10) = 0x5da888;
    GAME_VAR(int32_t, 0x5f2ff0) = GAME_VAR(int32_t, 0x5f2ff0) - 1;
    if (GAME_VAR(int32_t, 0x5f2ff0) == 0) {
        if (GAME_VAR(uint32_t *, 0x5f2ff8) != 0) {
            uint32_t *o = GAME_VAR(uint32_t *, 0x5f2ff8);
            CALL_THIS(((uint32_t *)*o)[0x34 / 4], o, 1);
            GAME_VAR(uint32_t *, 0x5f2ff8) = 0;
        }
        if (GAME_VAR(uint32_t *, 0x5f2ff4) != 0) {
            uint32_t *o = GAME_VAR(uint32_t *, 0x5f2ff4);
            CALL_THIS(((uint32_t *)*o)[0x34 / 4], o, 1);
            GAME_VAR(uint32_t *, 0x5f2ff4) = 0;
        }
    }
    return CALL_THIS(0x45cfe0, self);
}
