#include "../types/window_finder.h"

/* lets go of a string's text, the way Text_Release does */
static inline void DropText(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* Keeps the file name of the path (without its folders) in this finder, then looks for the other copy's window. */
GAME_FN(0x5445c0, THISCALL, uint32_t, WindowFinder_ActivateByExePath, (WindowFinder *self, char *path)) {
    String full_path, file_name;

    if (CALL(WindowFinder_LoadToolhelp, self) != 0)
        return 1;

    full_path.alloc = (uint8_t)(uint32_t)path;
    uint32_t length = 0;
    while (path[length] != 0)
        length++;
    String_Reset(&full_path);
    if ((uint8_t)CALL(String_Reserve, &full_path, length, 1) != 0) {
        char *to = full_path.text;
        for (uint32_t i = 0; i < length; i++)
            to[i] = path[i];
        CALL(String_SetLength, &full_path, length);
    }

    uint32_t stripped = CALL(Path_StripDir, &file_name, &full_path);
    CALL(String_AssignSub, self, stripped, 0, String_NoPosition);

    DropText((uint8_t *)file_name.text);
    uint8_t *text = (uint8_t *)full_path.text;
    String_Reset(&file_name);
    DropText(text);
    String_Reset(&full_path);

    return CALL(WindowFinder_EnumWindows, self);
}
