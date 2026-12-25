#include "../types/game_file.h"

/* Writes a string into the file's stream through Output_Printf. */
GAME_FN(0x5421a0, THISCALL, uint32_t, GameFile_WriteString, (GameFile *self, String *string)) {
    uint32_t stream = self->handle;
    if (stream == 0) {
        return 0xffffffff;
    }
    int32_t written = (int32_t)CALL(Output_Printf, stream, STR(0x5eca4c, "%s"), String_Text(string));
    return (uint32_t)(written < 0);
}
