#include "../types/game_file.h"

/* calls the destructor, then frees the object if the delete flag is set */
GAME_FN(0x540e60, THISCALL, uint32_t, GameFile_Delete, (GameFile *file, uint32_t flags)) {
    CALL(GameFile_Destruct, file);
    if (flags & 1) {
        CALL(Mem_Free, file);
    }
    return (uint32_t)file;
}
