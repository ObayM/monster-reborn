#include "../decomp.h"

/* Gets the mouse cursor position relative to the client area; clears two flag bytes if it is outside it */
GAME_FN(0x54ae20, THISCALL, uint32_t, Mouse_GetClientPos_54ae20, (uint8_t *self, int32_t *outX, int32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile int32_t *cur = (volatile int32_t *)(frame + 0x0c);
    volatile int32_t *org = (volatile int32_t *)(frame + 0x14);
    volatile int32_t *rc  = (volatile int32_t *)(frame + 0x1c);
    volatile int32_t *voutX = (volatile int32_t *)outX;
    volatile int32_t *voutY = (volatile int32_t *)outY;
    volatile uint8_t *vself = (volatile uint8_t *)self;
    uint32_t hwnd;

    org[0] = 0;
    org[1] = 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da27c), (uint32_t)(void *)cur);
    if ((CALL_CDECL(0x494030) & 0xff) != 0) {
        *voutX = cur[0];
        *voutY = cur[1];
        return 0;
    }
    hwnd = CALL_CDECL(0x494020);
    CALL_STD(GAME_VAR(uint32_t, 0x5da28c), hwnd, (uint32_t)(void *)org);
    *voutX = cur[0] - org[0];
    *voutY = cur[1] - org[1];
    if (vself[8] == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da29c), hwnd, (uint32_t)(void *)cur);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2fc), hwnd, (uint32_t)(void *)rc);
        if (cur[0] < 0 || rc[2] <= cur[0] || cur[1] < 0 || rc[3] <= cur[1]) {
            vself[5] = 0;
            vself[4] = 0;
        }
    }
    return 0;
}
