#include "../decomp.h"

/* window message handler: handles the Quit/Version/options menu commands and two custom messages */
GAME_FN(0x47fa20, THISCALL, uint32_t, MainWindow_OnMessage, (void *self, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam)) {
    if (msg == 0x111) {
        uint32_t id = wParam & 0xffff;
        if (id - 0x9c41 <= 0x13) {
            switch (id) {
            case 0x9c41: {
                uint32_t r = WIN32(MessageBoxA,
                                      CALL(WinApp_GetCurrentWindow),
                                      (uint32_t)STR(0x5ec74c, "Quit Yu-Gi-Oh!?"), (uint32_t)STR(0x5ec75c, "Quit Game"), 0x40104);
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
                CALL(Game_ApplyDisplayMode, (void *)FIELD(uint32_t, self, 4), 0);
                return 0;
            case 0x9c43:
                CALL(Game_ApplyDisplayMode, (void *)FIELD(uint32_t, self, 4), 0x10);
                return 0;
            case 0x9c44:
                CALL(Game_ApplyDisplayMode, (void *)FIELD(uint32_t, self, 4), 0x18);
                return 0;
            case 0x9c48:
                CALL(Game_ApplyDisplayMode, (void *)FIELD(uint32_t, self, 4), 0x20);
                return 0;
            case 0x9c54: {
                uint32_t hMenu = WIN32(GetMenu, hwnd);
                uint32_t state = WIN32(GetMenuState, hMenu, 0x9c54, 0);
                uint32_t check = (state & 8) ? 2 : 8;
                hMenu = WIN32(GetMenu, hwnd);
                WIN32(CheckMenuItem, hMenu, 0x9c54, check);
                return 0;
            }
            case 0x9c49:
                WIN32(MessageBoxA,
                         CALL(WinApp_GetCurrentWindow),
                         (uint32_t)STR(0x5ec714, "Yu-Gi-Oh!\n    Power Of Chaos\n\nVersion 1.00.000\n"), (uint32_t)STR(0x5ec744, "Version"), 0x40000);
                return 0;
            }
        }
    } else if (msg == 0x211) {
        uint32_t child = FIELD(uint32_t, self, 4);
        if (CALL(Display_IsFullscreen, (uint8_t *)child + 0xc) & 0xff) {
            WIN32(DrawMenuBar, hwnd);
        }
        uint32_t t = CALL(ThreadTable_GetApp);
        CALL(Window_HideCursor, (uint8_t *)t + 0x14, 0);
        return 0;
    } else if (msg == 0x212) {
        CALL(Font_SetShadowColor, (void *)(uint32_t)Mouse_Object, 2);
        return 0;
    }
    return 0;
}
