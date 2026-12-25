#include "../types/movie.h"

/* forwards four arguments to the movie's frame update, vtable slot 0x4c */
GAME_FN(0x54b8b0, THISCALL, uint32_t, MovieRef_UpdateFrame,
        (MovieRef *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)) {
    return VCALL(self->player, 0x4c, a0, a1, a2, a3);
}
