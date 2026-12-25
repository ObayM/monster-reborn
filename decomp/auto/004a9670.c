#include "../decomp.h"

typedef struct Rect32 {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect32;
_Static_assert(offsetof(Rect32, left) == 0 && offsetof(Rect32, top) == 4 &&
               offsetof(Rect32, right) == 8 && offsetof(Rect32, bottom) == 0xc, "Rect32");

/* walks top-level windows, feeds small-enough qualifying rects to a collector, then checks the collected count */
GAME_FN(0x4a9670, THISCALL, uint32_t, ScanWindows_4a9670, (uint8_t *self, uint8_t *arg)) {
    uint32_t hWnd = CALL_STD(GAME_VAR(uint32_t, 0x5da298), 0u); /* GetTopWindow(NULL) */
    while (hWnd != 0) {
        if ((uint8_t)CALL(Window_FindInChain, self, hWnd) != 0) {
            Rect32 rc;
            CALL_STD(GAME_VAR(uint32_t, 0x5da294), hWnd, &rc); /* GetWindowRect */
            if (rc.right > 0 && rc.bottom > 0) {
                int32_t maxW = FIELD(int32_t, self, 0x10);
                int32_t maxH = FIELD(int32_t, self, 0x14);
                if (rc.left <= maxW && rc.top <= maxH) {
                    int32_t rw = (int32_t)((uint32_t)rc.right - (uint32_t)rc.left);
                    int32_t rh = (int32_t)((uint32_t)rc.bottom - (uint32_t)rc.top);
                    if (rw <= maxW && rh <= maxH) {
                        CALL(Vec16_Insert_4a7c10, arg, FIELD(uint32_t, arg, 8), 1u, &rc);
                    }
                }
            }
        }
        hWnd = CALL_STD(GAME_VAR(uint32_t, 0x5da290), hWnd, 2u); /* GetWindow(hWnd, GW_HWNDNEXT) */
        if (hWnd == FIELD(uint32_t, self, 0x1b4)) break;
    }
    if (FIELD(uint32_t, arg, 4) == 0) return 1u;
    {
        uint32_t d = FIELD(uint32_t, arg, 8) - FIELD(uint32_t, arg, 4);
        uint32_t s = (d >> 4) | ((int32_t)d < 0 ? 0xF0000000u : 0u); /* sar eax, 4 */
        return (s & 0xFFFFFF00u) | (s == 0 ? 1u : 0u);
    }
}
