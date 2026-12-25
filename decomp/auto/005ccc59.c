#include "../decomp.h"

/* reports a CRT runtime error code: writes its message to stdout for console apps,
   otherwise shows the standard "Runtime Error!" message box with the program path */
GAME_FN(0x5ccc59, CDECLCALL, void, Runtime_ErrorReport, (uint32_t code)) {
    uint32_t *p;
    uint32_t idx;
    uint32_t mode;
    uint32_t len;
    uint32_t handle;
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
        len = CALL(strlen_5c6070, (uint32_t)text);
        handle = WIN32(GetStdHandle, 0xfffffff4u);
        WIN32(WriteFile, handle, (uint32_t)text, len, (uint32_t)&code, 0);
        return;
    }

    if (code == 0xfc) {
        return;
    }

    if (WIN32(GetModuleFileNameA, 0, (uint32_t)path, 0x104) == 0) {
        CALL(strcpy_5c91b0, (uint32_t)path, STR(0x5de894, "<program name unknown>"));
    }

    prog = path;
    len = CALL(strlen_5c6070, (uint32_t)path);
    if (len + 1 > 0x3c) {
        len = CALL(strlen_5c6070, (uint32_t)path);
        prog = path + len - 0x3b;
        CALL(strncpy_5c3700, (uint32_t)prog, STR(0x5de890, "..."), 3);
    }

    CALL(strcpy_5c91b0, (uint32_t)msg, STR(0x5de874, "Runtime Error!\n\nProgram: "));
    CALL(strcat_5c91c0, (uint32_t)msg, (uint32_t)prog);
    CALL(strcat_5c91c0, (uint32_t)msg, 0x5de870);
    CALL(strcat_5c91c0, (uint32_t)msg, (uint32_t)*(const char **)(0x5f1f54 + idx * 8));
    CALL(ShowMessageBox_5ce62f, (uint32_t)msg, STR(0x5de848, "Microsoft Visual C++ Runtime Library"), 0x12010);
}
