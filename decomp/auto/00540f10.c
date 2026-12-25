#include "../types/game_file.h"

/* destructor-style: sets the base vtable pointer, and frees the object when the delete flag is set */
GAME_FN(0x540f10, THISCALL, uint32_t, GameFile_DeleteBase, (GameFile *file, uint32_t flags)) {
    file->vtbl = ADDR(GameFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, file);
    }
    return (uint32_t)file;
}
