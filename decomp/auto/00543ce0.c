#include "../types/std.h"

/* Writes each line's text to the file named by path; 1 if it can't be opened, 2 if a write fails */
GAME_FN(0x543ce0, STDCALL, uint32_t, GameFile_SaveLines, (String *path, Vector *lines)) {
    int32_t count;
    uint8_t *entry = lines->first;

    if (entry == NULL)
        count = 0;
    else
        count = (int32_t)(lines->last - entry) >> 4;

    uint32_t handle = CALL(Crt_FOpen, String_Text(path), ADDR(GameFile_WriteMode));
    if (handle == 0)
        return 1;

    if (count > 0) {
        int32_t i = 0;
        uint32_t offset = 0;
        do {
            uint32_t text = FIELD(uint32_t, entry + offset, 4);
            if (text == 0)
                text = ADDR(String_Empty);

            if ((int32_t)CALL(Output_Printf, handle, text) < 0)
                return 2;

            i++;
            offset += 0x10;
        } while (i < count);
    }

    CALL(Crt_FClose, handle);
    return 0;
}
