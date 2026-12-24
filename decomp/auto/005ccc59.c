#include "../decomp.h"

/* reports a CRT runtime error code: writes its message to stdout for console apps,
   otherwise shows the standard "Runtime Error!" message box with the program path */
GAME_FN(0x5ccc59, CDECLCALL, void, Runtime_ErrorReport_5ccc59, (uint32_t code)) {
    uint32_t *p;
    uint32_t idx;
    uint32_t found;
    uint32_t mode;
    uint32_t len;
    uint32_t handle;
    uint32_t written;
    char path[260];
    char msg[160];
    char *prog;
    const char *text;

    idx = 0;
    p = (uint32_t *)0x5f1f50;
    do {
        if (code == *p) break;
        p += 2;
        idx++;
    } while ((int32_t)(uint32_t)p < 0x5f1fe0);

    if (code != *(uint32_t *)(0x5f1f50 + idx * 8)) {
        return;
    }

    mode = GAME_VAR(uint32_t, 0xa53928);
    if (mode == 1 || (mode == 0 && GAME_VAR(uint32_t, 0x5f0ee4) == 1)) {
        text = *(const char **)(0x5f1f54 + idx * 8);
        len = CALL_CDECL(0x5c6070, (uint32_t)text);
        handle = CALL_STD(GAME_VAR(uint32_t, 0x5da0d4), 0xfffffff4u);
        written = 0;
        CALL_STD(GAME_VAR(uint32_t, 0x5da06c), handle, (uint32_t)text, len, (uint32_t)&written, 0);
        return;
    }

    if (code == 0xfc) {
        return;
    }

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da094), 0, (uint32_t)path, 0x104) == 0) {
        CALL_CDECL(0x5c91b0, (uint32_t)path, 0x5de894);
    }

    prog = path;
    len = CALL_CDECL(0x5c6070, (uint32_t)path);
    if (len + 1 > 0x3c) {
        len = CALL_CDECL(0x5c6070, (uint32_t)path);
        prog = path + len - 0x3b;
        CALL_CDECL(0x5c3700, (uint32_t)prog, 0x5de890, 3);
    }

    CALL_CDECL(0x5c91b0, (uint32_t)msg, 0x5de874);
    CALL_CDECL(0x5c91c0, (uint32_t)msg, (uint32_t)prog);
    CALL_CDECL(0x5c91c0, (uint32_t)msg, 0x5de870);
    CALL_CDECL(0x5c91c0, (uint32_t)msg, (uint32_t)*(const char **)(0x5f1f54 + idx * 8));
    CALL_CDECL(0x5ce62f, (uint32_t)msg, 0x5de848, 0x12010);
    (void)found;
}
