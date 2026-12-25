#include "../decomp.h"

/* probes whether a file can be opened for reading; falls back to a default path when the name is NULL */
GAME_FN(0x4a5500, STDCALL, uint32_t, File_CanOpen, (uint32_t *param)) {
    const char *lpFileName = (const char *)param[1];
    uint32_t h;

    if (lpFileName == NULL) {
        lpFileName = (const char *)ADDR(String_Empty);
    }
    h = WIN32(CreateFileA, lpFileName, 0x80000000, 1, 0, 3, 0x80, 0);
    if (h == 0xffffffff) {
        return 0xffffff00;
    }
    WIN32(CloseHandle, h);
    return 1;
}
