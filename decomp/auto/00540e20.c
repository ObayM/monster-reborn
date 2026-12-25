#include "../types/game_file.h"

/* constructor: zero-initialises a GameFile; the path's allocator byte gets the top byte of `this` (uninitialised-stack quirk reproduced) */
GAME_FN(0x540e20, THISCALL, uint32_t, GameFile_Construct, (uint32_t self)) {
    GameFile *file = (GameFile *)self;
    file->path.alloc = (uint8_t)(self >> 24);
    file->path.text = NULL;
    file->path.length = 0;
    file->path.room = 0;
    file->vtbl = ADDR(GameFile_Vtable);
    file->handle = 0;
    file->memory = NULL;
    file->size = 0;
    file->data = NULL;
    file->encoded = 0;
    file->temporary = 0;
    file->in_archive = 0;
    file->in_memory = 0;
    file->unpacked_size = 0;
    file->archive_offset = 0;
    return self;
}
