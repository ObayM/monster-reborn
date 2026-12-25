#include "../types/movie.h"

/* forwards to the movie's frame surface, vtable slot 0x50 */
GAME_FN(0x54b8c0, THISCALL, uint32_t, MovieRef_GetFrameSurface, (MovieRef *self, uint32_t arg)) {
    return VCALL(self->player, 0x50, arg);
}
