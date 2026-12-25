#include "../types/game_file.h"

/* puts the file name part of the file's path into the string dst */
GAME_FN(0x5419f0, THISCALL, uint32_t, GameFile_GetFileName, (GameFile *file, String *dst)) {
    CALL(Path_StripDir, dst, &file->path);
    return (uint32_t)dst;
}
