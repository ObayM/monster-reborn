#include "../types/game_file.h"

/* virtual-base adjustor thunk: steps back to the GameFile part and forwards to its virtual Read */
GAME_FN(0x492bd0, THISCALL, uint32_t, WavFile_Read, (uint8_t *self, uint32_t buffer, uint32_t size)) {
    GameFile *file = (GameFile *)(self - *(uint32_t *)(self - 4) - 0x34);
    return VCALL(file, GAMEFILE_READ, buffer, size);
}
