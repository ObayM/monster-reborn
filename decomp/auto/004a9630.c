#include "../decomp.h"

/* walks the window chain until it finds the game's stored window handle */
GAME_FN(0x4a9630, THISCALL, uint32_t, Window_FindInChain_4a9630, (void *self, uint32_t hwnd)) {
    uint32_t h = CALL_STD(GAME_VAR(uint32_t, 0x5da290), hwnd, 4);

    if (h != FIELD(uint32_t, self, 0x1b4)) {
        for (;;) {
            if (h == 0) {
                return 0;
            }
            h = CALL_STD(GAME_VAR(uint32_t, 0x5da290), h, 4);
            if (h == FIELD(uint32_t, self, 0x1b4)) {
                break;
            }
        }
    }
    /* original sets only AL, leaving the upper bits of the handle in EAX */
    return (h & 0xffffff00u) | 1u;
}
