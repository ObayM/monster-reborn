#include "../types/movie.h"

/* Creates the DirectShow multimedia stream object. */
GAME_FN(0x54bbd0, THISCALL, uint32_t, MovieStream_Construct, (MovieStream *self)) {
    self->vtbl = ADDR(MovieStream_Vtable);
    CALL(Com_InitThread);
    if ((int32_t)WIN32(CoCreateInstance, ADDR(Movie_ClsidAMultiMediaStream), 0, 1, ADDR(Movie_IidIMediaStream), &self->com) < 0) {
        Movie_HasDirectShow = 0;
        self->com = 0;
        return (uint32_t)self;
    }
    Movie_HasDirectShow = 1;
    return (uint32_t)self;
}
