/* Window menu and messages */
#include "../types/game.h"

GAME_EMPTY_INIT(0x47f940, MainWindow_StaticInit)

/* Updates the checkmarks on the main window's menu items based on the selected mode */
GAME_FN(0x47f970, STDCALL, void, MainWindow_CheckDisplayMenu, (int32_t mode)) {
    static const uint32_t ids[4] = { 0x9c42, 0x9c43, 0x9c44, 0x9c48 };
    static const int32_t modes[4] = { 0, 0x10, 0x18, 0x20 };

    /* an unknown mode stays as it is, so it then matches no item unless it is 0 to 3 */
    for (int i = 0; i < 4; i++) {
        if (modes[i] == mode)
            mode = i;
    }

    uint32_t menu = WIN32(GetMenu, CALL(WinApp_GetCurrentWindow));
    if (menu != 0) {
        for (int i = 0; i < 4; i++) {
            if (i == mode)
                WIN32(CheckMenuItem, menu, ids[i], 8);
            else
                WIN32(CheckMenuItem, menu, ids[i], 0);
        }
    }
}

/* window message handler: handles the Quit/Version/options menu commands and two custom messages */
GAME_FN(0x47fa20, THISCALL, uint32_t, MainWindow_OnMessage, (void *self, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam)) {
    /* the handler object the Game keeps at main_window: vtable first, then the Game */
    struct MainWindow { uint32_t vtbl; Game *game; };

    if (msg == 0x111) {
        uint32_t command = wParam & 0xffff;
        if (command - 0x9c41 <= 0x13) {
            switch (command) {
            case 0x9c41: {
                uint32_t answer = WIN32(MessageBoxA, CALL(WinApp_GetCurrentWindow),
                                        STR(0x5ec74c, "Quit Yu-Gi-Oh!?"), STR(0x5ec75c, "Quit Game"), 0x40104);
                if (answer == 6) {
                    Game *game = ((struct MainWindow *)self)->game;
                    uint32_t object = game->unknown_04;
                    uint32_t vtable = *(uint32_t *)(object + 4);
                    CALL_THIS(*(uint32_t *)(vtable + 0x18), (void *)(object + 4));
                    return 0;
                }
                break;
            }
            case 0x9c42:
                CALL(Game_ApplyDisplayMode, ((struct MainWindow *)self)->game, 0);
                return 0;
            case 0x9c43:
                CALL(Game_ApplyDisplayMode, ((struct MainWindow *)self)->game, 0x10);
                return 0;
            case 0x9c44:
                CALL(Game_ApplyDisplayMode, ((struct MainWindow *)self)->game, 0x18);
                return 0;
            case 0x9c48:
                CALL(Game_ApplyDisplayMode, ((struct MainWindow *)self)->game, 0x20);
                return 0;
            case 0x9c49:
                WIN32(MessageBoxA, CALL(WinApp_GetCurrentWindow),
                      STR(0x5ec714, "Yu-Gi-Oh!\n    Power Of Chaos\n\nVersion 1.00.000\n"), STR(0x5ec744, "Version"), 0x40000);
                return 0;
            case 0x9c54: {
                uint32_t menu = WIN32(GetMenu, hwnd);
                uint32_t state = WIN32(GetMenuState, menu, 0x9c54, 0);
                uint32_t check = (state & 8) ? 2 : 8;
                menu = WIN32(GetMenu, hwnd);
                WIN32(CheckMenuItem, menu, 0x9c54, check);
                return 0;
            }
            }
        }
    } else if (msg == 0x211) {
        Game *game = ((struct MainWindow *)self)->game;
        if (CALL(Display_IsFullscreen, &game->display) & 0xff)
            WIN32(DrawMenuBar, hwnd);
        uint32_t app = CALL(ThreadTable_GetApp);
        CALL(Window_HideCursor, (uint8_t *)app + 0x14, 0);
        return 0;
    } else if (msg == 0x212) {
        CALL(Font_SetShadowColor, Mouse_Object, 2);
        return 0;
    }
    return 0;
}
