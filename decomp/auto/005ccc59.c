#include "../decomp.h"

/* reports a CRT runtime error code: writes its message to stdout for console apps,
   otherwise shows the standard "Runtime Error!" message box with the program path */
GAME_FN(0x5ccc59, CDECLCALL, void, Runtime_ErrorReport, (uint32_t code)) {
    uint32_t *entry;
    uint32_t idx;
    uint32_t mode;
    uint32_t len;
    uint32_t handle;
    char path[260];
    char msg[160];
    char *prog;
    const char *text;

    /* look up the code in the table of runtime error messages (code, text pairs) */
    idx = 0;
    entry = (uint32_t *)ADDR(Except_ActTable);
    do {
        if (code == *entry) break;
        entry += 2;
        idx++;
    } while ((int32_t)(uint32_t)entry < ADDR(ExtFloat_DoubleFlag));

    if (code != *(uint32_t *)(ADDR(Except_ActTable) + idx * 8))
        return;

    mode = Crt_ErrorMode;
    if (mode == 1 || (mode == 0 && Crt_AppType == 1)) {
        text = *(const char **)(ADDR(Except_MessageTable) + idx * 8);
        len = CALL(Crt_StrLen, text);
        handle = WIN32(GetStdHandle, 0xfffffff4u);
        WIN32(WriteFile, handle, text, len, &code, 0);
        return;
    }

    if (code == 0xfc)
        return;

    if (WIN32(GetModuleFileNameA, 0, path, 0x104) == 0) {
        CALL(Crt_StrCopy, path, STR(0x5de894, "<program name unknown>"));
    }

    prog = path;
    len = CALL(Crt_StrLen, path);
    if (len + 1 > 0x3c) {
        len = CALL(Crt_StrLen, path);
        prog = path + len - 0x3b;
        CALL(Crt_StrNCopy, prog, STR(0x5de890, "..."), 3);
    }

    CALL(Crt_StrCopy, msg, STR(0x5de874, "Runtime Error!\n\nProgram: "));
    CALL(Crt_StrAppend, msg, prog);
    CALL(Crt_StrAppend, msg, ADDR(Runtime_NewlineCrLf));
    CALL(Crt_StrAppend, msg, *(const char **)(ADDR(Except_MessageTable) + idx * 8));
    CALL(Crt_ShowMessageBox, msg, STR(0x5de848, "Microsoft Visual C++ Runtime Library"), 0x12010);
}
