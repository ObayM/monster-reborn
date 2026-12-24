#include "../decomp.h"

/* destructor: resets vtables, releases shared refcounted statics, destroys members and base */
GAME_FN(0x4188f0, THISCALL, uint32_t, sub_4188f0_4188f0, (uint32_t *self)) {
    uint32_t p;
    uint32_t *obj;

    self[0] = 0x5da868;
    GAME_VAR(int32_t, 0x5f2fd0) = GAME_VAR(int32_t, 0x5f2fd0) - 1;
    if (GAME_VAR(int32_t, 0x5f2fd0) == 0) {
        p = GAME_VAR(uint32_t, 0x5f2fd4);
        if (p != 0) {
            CALL_THIS(0x41eed0, p);
            CALL_CDECL(0x54a2d0, p);
            GAME_VAR(uint32_t, 0x5f2fd4) = 0;
        }
        obj = GAME_VAR(uint32_t *, 0x5f2fd8);
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
            GAME_VAR(uint32_t, 0x5f2fd8) = 0;
        }
    }
    self[0xac / 4] = 0x5da720;
    GAME_VAR(int32_t, 0x5f33e8) = GAME_VAR(int32_t, 0x5f33e8) - 1;
    if (GAME_VAR(int32_t, 0x5f33e8) == 0) {
        obj = GAME_VAR(uint32_t *, 0x5f33ec);
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }
    CALL_THIS(0x41eed0, (uint8_t *)self + 0x54);
    return CALL_THIS(0x45cfe0, self);
}
