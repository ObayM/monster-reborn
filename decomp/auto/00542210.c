#include "../types/game_file.h"

/* The data starts past the YPK1 mark when the file is encoded. */
GAME_FN(0x542210, THISCALL, int32_t, GameFile_GetSize, (GameFile *self)) {
    uint32_t size = self->size;
    if (self->encoded) {
        size -= 4;
    }
    return size;
}
