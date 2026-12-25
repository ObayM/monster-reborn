#include "../types/game_file.h"

/* Also frees the loaded data and deletes a temporary copy. */
GAME_FN(0x540f30, THISCALL, uint32_t, GameFile_Close, (GameFile *file)) {
    if (file->handle != 0) {
        uint32_t result = CALL(Crt_FClose, file->handle);
        file->handle = 0;
        return result;
    }
    if (file->in_memory) {
        file->memory = NULL;
        file->size = 0;
        file->data = NULL;
        file->in_memory = 0;
    }
    if (file->memory != NULL) {
        WIN32(GlobalFree, file->memory);
        file->memory = NULL;
        file->size = 0;
        file->data = NULL;
    }
    if (file->temporary) {
        uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, file, 0), GAMEFILE_DELETE_ON_DISK);
        file->temporary = 0;
        CALL_THIS(fn, file, &file->path);
    }
    file->in_archive = 0;
    return 0;
}
