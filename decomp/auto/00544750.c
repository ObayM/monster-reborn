#include "../decomp.h"

/* compares a window's title against a stored string; if it matches, activates the window and returns 0, else 1 */
GAME_FN(0x544750, THISCALL, uint32_t, Window_ActivateIfTitleMatches, (uint32_t *self, uint32_t hwnd)) {
    char buf[260];
    if (CALL(FindWindowProcessName_544820, self, hwnd, (uint32_t)buf, 0x104) == 0) {
        const char *s = (const char *)FIELD(uint32_t, self, 4);
        if (s == NULL) {
            s = (const char *)0x5da40c;
        }
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da070), (uint32_t)s, (uint32_t)buf) == 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da308), hwnd, 1);
            CALL_STD(GAME_VAR(uint32_t, 0x5da30c), hwnd);
            return 0;
        }
    }
    return 1;
}
