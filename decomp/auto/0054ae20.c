#include "../decomp.h"

/* Gets the mouse cursor position relative to the client area; clears two flag bytes if the cursor is outside it */
GAME_FN(0x54ae20, THISCALL, uint32_t, Mouse_GetClientPos_54ae20, (uint8_t *self, int32_t *outX, int32_t *outY)) {
    int32_t cur[2];
    int32_t org[2];
    int32_t rc[4];
    uint32_t hwnd;

    org[0] = 0;
    org[1] = 0;
    CALL_STD(GAME_VAR(uint32_t, 0x5da27c), (uint32_t)cur);
    if ((CALL_CDECL(0x494030) & 0xff) != 0) {
        *outX = cur[0];
        *outY = cur[1];
        return 0;
    }
    hwnd = CALL_CDECL(0x494020);
    CALL_STD(GAME_VAR(uint32_t, 0x5da28c), hwnd, (uint32_t)org);
    *outX = cur[0] - org[0];
    *outY = cur[1] - org[1];
    if (self[8] == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da29c), hwnd, (uint32_t)cur);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2fc), hwnd, (uint32_t)rc);
        if (cur[0] < 0 || rc[2] <= cur[0] || cur[1] < 0 || rc[3] <= cur[1]) {
            self[5] = 0;
            self[4] = 0;
        }
    }
    return 0;
}
