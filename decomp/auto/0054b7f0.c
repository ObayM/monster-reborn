#include "../types/movie.h"

/* tail-jumps to the player's GetPosition method */
GAME_FN(0x54b7f0, THISCALL, uint32_t, MovieRef_GetPosition, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), MOVIE_GET_POSITION);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}
