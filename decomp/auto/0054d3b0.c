#include "../decomp.h"

/* the hook gets the hook base, the movie proper sits 4 bytes further on */
GAME_FN(0x54d3b0, THISCALL, uint32_t, Movie_DeleteFromHook, (uint32_t self, uint32_t flags)) {
    return CALL(Movie_Delete, self - 4, flags);
}
