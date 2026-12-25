#include "../decomp.h"

/* probes whether a file can be opened for reading; falls back to a default path when the name is NULL */
GAME_FN(0x4a5500, STDCALL, uint32_t, File_CanOpen, (uint32_t *param)) {
    const char *filename = (const char *)param[1];

    if (filename == NULL) {
        filename = (const char *)ADDR(String_Empty);
    }
    uint32_t handle = WIN32(CreateFileA, filename, 0x80000000, 1, 0, 3, 0x80, 0);
    if (handle == 0xffffffff) {
        return 0xffffff00;
    }
    WIN32(CloseHandle, handle);
    return 1;
}
