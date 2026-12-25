#include "../decomp.h"

/* Creates the DirectShow multimedia stream object. */
GAME_FN(0x54bbd0, THISCALL, uint32_t, MovieStream_Construct, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x00) = ADDR(MovieStream_Vtable);
    CALL(Com_InitThread);
    if ((int32_t)WIN32(CoCreateInstance, 0x5deac0, 0, 1, 0x5dead0, (uint32_t)(self + 1)) < 0) {
        Movie_HasDirectShow = 0;
        FIELD(uint32_t, self, 0x04) = 0;
        return (uint32_t)self;
    }
    Movie_HasDirectShow = 1;
    return (uint32_t)self;
}
