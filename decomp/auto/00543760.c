#include "../types/game_file.h"

/* seeks the file handle back to the file's start and refreshes the cached data pointer */
GAME_FN(0x543760, THISCALL, void, GameFile_Rewind, (GameFile *self)) {
    if (self->handle != 0)
        CALL(Crt_FSeek, self->handle, self->archive_offset, 0);
    self->data = (uint8_t *)VCALL(self, GAMEFILE_GET_DATA);
}
