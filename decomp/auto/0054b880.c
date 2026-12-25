#include "../types/movie.h"

/* tail-jumps to the movie's virtual method at vtable slot 0x5c */
GAME_FN(0x54b880, THISCALL, uint32_t, MovieRef_GetCenterFlag, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x5c);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}
