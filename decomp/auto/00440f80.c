#include "../decomp.h"

/* per-frame update: bumps counter at 0x178 when flag 0x19 is set, otherwise on state 0x14==0 reponses to two flag checks, moves/dispatches event 0 */
GAME_FN(0x440f80, THISCALL, void, sub_440f80_440f80, (uint8_t *self)) {
    CALL_THIS(0x4880e0, self);
    if (*(uint8_t *)(self + 0x19) != 0) {
        uint32_t v = *(uint32_t *)(self + 0x178);
        v = v + 1;
        *(uint32_t *)(self + 0x178) = v;
        return;
    }
    if (*(uint32_t *)(self + 0x14) == 0) {
        uint32_t x;
        if ((CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 3) & 0xff) != 0) {
            x = *(uint32_t *)(self + 0x1c) - 0x32;
        } else {
            if ((CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 4) & 0xff) == 0) {
                return;
            }
            x = *(uint32_t *)(self + 0x1c) + 0x32;
        }
        int32_t h = *(int32_t *)(self + 0x30);
        uint32_t off20 = *(uint32_t *)(self + 0x20);
        uint32_t y = (uint32_t)(h / 2) + off20 - 0x19;
        CALL_FAST(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), off20, x, y);
        CALL_CDECL(0x44ef40, 0);
    }
}
