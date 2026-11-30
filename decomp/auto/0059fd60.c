#include "../decomp.h"

/* state-machine step on globals at 0xa57800..0xa5780e; dispatches on the state byte at 0xa57809 */
GAME_FN(0x59fd60, CDECLCALL, void, sub_59fd60_59fd60, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t state = (GAME_VAR(uint32_t, 0xa57808) & 0xffff) >> 8;
    uint32_t key;
    if (state == 0) {
        uint32_t a = (GAME_VAR(uint16_t, 0xa5780a) >> 8) & 1;
        uint32_t b = GAME_VAR(uint32_t, 0xa5780c) & 0xff;
        uint32_t r = CALL_CDECL(0x5796c0, a, b, p1) & 0xff;
        uint32_t lo = GAME_VAR(uint8_t, 0xa5780c);
        uint32_t t = (GAME_VAR(uint32_t, 0xa57808) & 0xff00) + 0x100;
        t ^= GAME_VAR(uint8_t, 0xa57808);
        GAME_VAR(uint16_t, 0xa5780c) = (uint16_t)((r << 8) | lo);
        GAME_VAR(uint16_t, 0xa57808) = (uint16_t)t;
        return;
    }
    if (state == 1) {
        uint32_t t = (GAME_VAR(uint32_t, 0xa57808) & 0xff00) + 0x100;
        t ^= GAME_VAR(uint8_t, 0xa57808);
        GAME_VAR(uint16_t, 0xa57808) = (uint16_t)t;
        return;
    }
    if (p1 != 0) {
        uint32_t b = GAME_VAR(uint8_t, 0xa5780e);
        key = ((((uint32_t)(GAME_VAR(uint16_t, 0xa5780a) & 0xff00) << 15) |
                (GAME_VAR(uint32_t, 0xa5780c) & 0x1f00)) << 8) |
              GAME_VAR(uint16_t, 0xa57802);
        if (p2 != 0) {
            CALL_CDECL(0x5ba6b0, key, b, p3, 1);
            GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
            return;
        }
        if (p3 != 0) {
            CALL_CDECL(0x5ba4d0, key, b, 1);
            GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
            return;
        }
        CALL_CDECL(0x5ba860, key, b);
    }
    GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
}
