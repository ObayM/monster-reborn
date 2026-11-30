#include "../decomp.h"

/* Updates the checkmarks on the main window's menu items based on the selected mode */
GAME_FN(0x47f970, STDCALL, void, Menu_CheckSelectedItem_47f970, (int32_t sel)) {
    int32_t vals[4];
    uint32_t ids[4];
    int32_t i;
    uint32_t hMenu;

    ids[0] = 0x9c42;
    ids[1] = 0x9c43;
    ids[2] = 0x9c44;
    ids[3] = 0x9c48;
    vals[0] = 0;
    vals[1] = 0x10;
    vals[2] = 0x18;
    vals[3] = 0x20;

    for (i = 0; i < 4; i++) {
        if (vals[i] == sel) {
            sel = i;
        }
    }

    hMenu = CALL_STD(GAME_VAR(uint32_t, 0x5da240), CALL_CDECL(0x494020));
    if (hMenu != 0) {
        for (i = 0; i < 4; i++) {
            if (i == sel) {
                CALL_STD(GAME_VAR(uint32_t, 0x5da23c), hMenu, ids[i], 8);
            } else {
                CALL_STD(GAME_VAR(uint32_t, 0x5da23c), hMenu, ids[i], 0);
            }
        }
    }
}
