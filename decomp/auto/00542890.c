#include "../types/game_file.h"

/* the file's position, minus where this file starts in its archive */
GAME_FN(0x542890, THISCALL, int32_t, GameFile_Tell, (GameFile *self)) {
    if (self->handle == 0) {
        return 0;
    }
    return (int32_t)CALL(Crt_FTell, self->handle) - (int32_t)self->archive_offset;
}
