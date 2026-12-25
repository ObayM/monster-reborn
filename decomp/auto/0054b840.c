#include "../types/movie.h"

/* reads the player's field 0x12e through an unnamed virtual slot */
GAME_FN(0x54b840, THISCALL, uint32_t, MovieRef_GetField12E, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x58);
    return CALL_THIS(fn, player);
}
