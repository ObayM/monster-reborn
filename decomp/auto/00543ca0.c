#include "../types/game_file.h"

/* Writes a vector's contents to the file. */
GAME_FN(0x543ca0, THISCALL, uint32_t, GameFile_SaveVector, (void *self, uint32_t param, Vector *vec)) {
    uint32_t first = (uint32_t)vec->first;
    uint32_t length = (first != 0) ? (uint32_t)(vec->last - vec->first) : 0;
    return VCALL(self, GAMEFILE_SAVE_DATA, param, first, length);
}
