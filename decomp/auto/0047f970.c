#include "../decomp.h"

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
