#include "../types/movie.h"

/* tail-calls the player's draw-position method, forwarding EDX and one stack argument */
GAME_FN(0x54b870, FASTCALL, uint32_t, MovieRef_GetDrawPos, (MovieRef *self, uint32_t edx_arg, uint32_t stack_arg)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x48);
    return CALL_FAST(fn, player, edx_arg, stack_arg);
}
