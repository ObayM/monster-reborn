#include "../types/movie.h"

/* tail-jumps to the player's GetVolume method */
GAME_FN(0x54b820, THISCALL, uint32_t, MovieRef_GetVolume, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), MOVIE_GET_VOLUME);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}
