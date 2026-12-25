#include "../types/game_file.h"

/* computes two virtual results, then forwards both plus the argument to a third virtual method */
GAME_FN(0x5421e0, THISCALL, uint32_t, GameFile_SaveAs, (GameFile *self, uint32_t arg)) {
    uint32_t vtbl = *(uint32_t *)self;
    uint32_t size = CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_GET_SIZE), self);
    uint32_t vtbl2 = *(uint32_t *)self;
    uint32_t data = CALL_THIS(*(uint32_t *)(vtbl2 + GAMEFILE_GET_DATA), self);
    return CALL_THIS(*(uint32_t *)(vtbl + GAMEFILE_SAVE_DATA), self, arg, data, size);
}
