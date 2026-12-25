#include "../types/window_finder.h"

/* lets go of a string's text, the way Text_Release does */
static void ReleaseStringText(uint32_t text) {
    if (text != 0) {
        uint8_t *block = (uint8_t *)(text - 1);
        uint8_t users = *block;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, block);
        } else {
            *block = (uint8_t)(users - 1);
        }
    }
}

/* builds a string from the path, stores it without its directory in this finder, then enumerates matching windows */
GAME_FN(0x5445c0, THISCALL, uint32_t, WindowFinder_ActivateByExePath, (WindowFinder *self, char *path)) {
    uint8_t full_path[16];      /* a String: alloc byte, text, length, room */
    uint8_t stripped_path[16];
    uint32_t length;
    uint32_t reserved;
    uint32_t stripped;
    uint32_t full_text;

    if (CALL(WindowFinder_LoadToolhelp, self) != 0)
        return 1;

    FIELD(uint8_t, full_path, 0) = (uint8_t)(uintptr_t)path;

    length = 0;
    {
        const char *s = path;
        while (s[length] != 0)
            length++;
    }

    FIELD(uint32_t, full_path, 4) = 0;
    FIELD(uint32_t, full_path, 8) = 0;
    FIELD(uint32_t, full_path, 0xc) = 0;

    reserved = CALL(String_Reserve, full_path, length, 1);
    if ((uint8_t)reserved != 0) {
        uint8_t *dst = (uint8_t *)FIELD(uint32_t, full_path, 4);
        const char *src = path;
        uint32_t i;
        for (i = 0; i < length; i++)
            dst[i] = src[i];

        CALL(String_SetLength, full_path, length);
    }

    stripped = CALL(Path_StripDir, stripped_path, full_path);
    CALL(String_AssignSub, self, stripped, 0, String_NoPosition);

    ReleaseStringText(FIELD(uint32_t, stripped_path, 4));
    full_text = FIELD(uint32_t, full_path, 4);

    FIELD(uint32_t, stripped_path, 4) = 0;
    FIELD(uint32_t, stripped_path, 8) = 0;
    FIELD(uint32_t, stripped_path, 0xc) = 0;

    ReleaseStringText(full_text);

    FIELD(uint32_t, full_path, 4) = 0;
    FIELD(uint32_t, full_path, 8) = 0;
    FIELD(uint32_t, full_path, 0xc) = 0;

    return CALL(WindowFinder_EnumWindows, self);
}
