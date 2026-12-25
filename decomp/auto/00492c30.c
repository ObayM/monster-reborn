#include "../types/game_file.h"

/* virtual-base adjustor thunk: steps back to the GameFile part and forwards to its virtual Seek */
GAME_FN(0x492c30, THISCALL, uint32_t, WavFile_SeekThunk, (uint8_t *self, uint32_t position)) {
    GameFile *file = (GameFile *)(self - (uint32_t)*(int32_t *)(self - 4) - 0x34);
    return VCALL(file, GAMEFILE_SEEK, position);
}
