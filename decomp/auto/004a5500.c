#include "../decomp.h"

/* probes whether a file can be opened for reading; falls back to a default path when the name is NULL */
GAME_FN(0x4a5500, STDCALL, uint32_t, File_CanOpen_4a5500, (uint32_t *param)) {
    const char *lpFileName = (const char *)param[1];
    uint32_t h;

    if (lpFileName == NULL) {
        lpFileName = (const char *)0x5da40c;
    }
    h = CALL_STD(GAME_VAR(uint32_t, 0x5da190), lpFileName, 0x80000000, 1, 0, 3, 0x80, 0);
    if (h == 0xffffffff) {
        return 0xffffff00;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), h);
    return 1;
}
