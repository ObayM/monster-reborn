#include "../types/game_file.h"

/* Returns the file's data, past the YPK1 mark when it is encoded. */
GAME_FN(0x542220, THISCALL, uint32_t, GameFile_GetData, (GameFile *self)) {
    uint8_t *data = self->memory;
    if (self->encoded != 0) {
        data += 4;
    }
    return (uint32_t)data;
}
