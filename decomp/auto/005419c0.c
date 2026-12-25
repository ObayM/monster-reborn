#include "../types/game_file.h"

/* puts the extension of the file's path into the string buf */
GAME_FN(0x5419c0, THISCALL, uint32_t, GameFile_GetExtension, (GameFile *file, String *buf)) {
    CALL(Path_GetExtension, buf, &file->path);
    return (uint32_t)buf;
}
