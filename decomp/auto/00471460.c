#include "../decomp.h"

/* moves a 16-byte temporary into this+0x2a8, then releases its refcounted buffer */
GAME_FN(0x471460, THISCALL, void, sub_471460, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *args = frame + 0x14;
    (void)a1; (void)a2; (void)a3; (void)a4;

    CALL_STD(0x4712a0, (uint32_t)args);
    CALL_THIS(0x44e420, self + 0x2a8, (uint32_t)args);

    uint32_t p = *(volatile uint32_t *)(frame + 0x18);
    if (p != 0) {
        uint8_t c = *(volatile uint8_t *)(p - 1);
        if (c != 0 && c != 0xff) {
            *(volatile uint8_t *)(p - 1) = (uint8_t)(c - 1);
            return;
        }
        CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
    }
}
