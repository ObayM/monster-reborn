#include "../types/game_file.h"

/* seeks the open file, from its current position */
GAME_FN(0x542870, THISCALL, uint32_t, GameFile_Seek, (GameFile *self, uint32_t offset)) {
    if (self->handle == 0) {
        return 0;
    }
    return CALL(Crt_FSeek, self->handle, offset, 1);
}
