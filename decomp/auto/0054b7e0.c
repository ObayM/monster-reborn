#include "../types/movie.h"

/* forwards one stack argument to the player's mode setter */
GAME_FN(0x54b7e0, THISCALL, uint32_t, MovieRef_SetModeByte, (MovieRef *self, uint32_t mode)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x24);
    return CALL_THIS(fn, player, mode);
}
