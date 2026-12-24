#include "../decomp.h"

/* one-shot teardown of the global container at 0x5f3328, guarded by a flag byte */
GAME_FN(0x45d2c0, CDECLCALL, void, Global_Teardown_45d2c0, (void)) {
    uint8_t guard = GAME_VAR(uint8_t, 0x5f32f8);
    if ((guard & 1) != 0) return;
    GAME_VAR(uint8_t, 0x5f32f8) = (uint8_t)(guard | 1);

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = 0x5f3328u;

    uint32_t obj = GAME_VAR(uint32_t, 0x5f332c);
    uint32_t first = *(uint32_t *)obj;
    CALL_THIS(0x412cd0, 0x5f3328u, slot, first, obj);

    obj = GAME_VAR(uint32_t, 0x5f332c);
    CALL_CDECL(0x54a2d0, obj);

    GAME_VAR(uint32_t, 0x5f332c) = 0;
    GAME_VAR(uint32_t, 0x5f3334) = 0;

    CALL_THIS(0x5c1e2d, (uint32_t)slot);

    uint32_t count = GAME_VAR(uint32_t, 0x5f3340) - 1;
    GAME_VAR(uint32_t, 0x5f3340) = count;
    if (count == 0) {
        uint32_t p = GAME_VAR(uint32_t, 0x5f2fc0);
        CALL_CDECL(0x54a2d0, p);
        GAME_VAR(uint32_t, 0x5f2fc0) = 0;
    }

    CALL_THIS(0x5c1ec9, (uint32_t)slot);
}
