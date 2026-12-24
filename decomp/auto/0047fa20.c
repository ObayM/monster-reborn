#include "../decomp.h"

/* window message handler: handles the Quit/Version/options menu commands and two custom messages */
GAME_FN(0x47fa20, THISCALL, uint32_t, WindowProc_47fa20, (void *self, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam)) {
    if (msg == 0x111) {
        uint32_t id = wParam & 0xffff;
        if (id - 0x9c41 <= 0x13) {
            switch (id) {
            case 0x9c41: {
                uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da2b8),
                                      CALL_CDECL(0x494020),
                                      (uint32_t)0x5ec74c, (uint32_t)0x5ec75c, 0x40104);
                if (r == 6) {
                    uint32_t a = FIELD(uint32_t, self, 4);
                    uint32_t obj = FIELD(uint32_t, a, 4);
                    uint32_t vtbl = FIELD(uint32_t, obj, 4);
                    CALL_THIS(FIELD(uint32_t, vtbl, 0x18), (void *)(obj + 4));
                    return 0;
                }
                break;
            }
            case 0x9c42:
                CALL_THIS(0x4108c0, (void *)FIELD(uint32_t, self, 4), 0);
                return 0;
            case 0x9c43:
                CALL_THIS(0x4108c0, (void *)FIELD(uint32_t, self, 4), 0x10);
                return 0;
            case 0x9c44:
                CALL_THIS(0x4108c0, (void *)FIELD(uint32_t, self, 4), 0x18);
                return 0;
            case 0x9c48:
                CALL_THIS(0x4108c0, (void *)FIELD(uint32_t, self, 4), 0x20);
                return 0;
            case 0x9c54: {
                uint32_t hMenu = CALL_STD(GAME_VAR(uint32_t, 0x5da240), hwnd);
                uint32_t state = CALL_STD(GAME_VAR(uint32_t, 0x5da244), hMenu, 0x9c54, 0);
                uint32_t check = (state & 8) ? 2 : 8;
                hMenu = CALL_STD(GAME_VAR(uint32_t, 0x5da240), hwnd);
                CALL_STD(GAME_VAR(uint32_t, 0x5da23c), hMenu, 0x9c54, check);
                return 0;
            }
            case 0x9c49:
                CALL_STD(GAME_VAR(uint32_t, 0x5da2b8),
                         CALL_CDECL(0x494020),
                         (uint32_t)0x5ec714, (uint32_t)0x5ec744, 0x40000);
                return 0;
            }
        }
    } else if (msg == 0x211) {
        uint32_t child = FIELD(uint32_t, self, 4);
        if (CALL_THIS(0x4a8d40, (uint8_t *)child + 0xc) & 0xff) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da248), hwnd);
        }
        uint32_t t = CALL_CDECL(0x494680);
        CALL_THIS(0x566d00, (uint8_t *)t + 0x14, 0);
        return 0;
    } else if (msg == 0x212) {
        CALL_THIS(0x544b40, (void *)GAME_VAR(uint32_t, 0x5f33e0), 2);
        return 0;
    }
    return 0;
}
