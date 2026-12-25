#include "../decomp.h"

/* one-time flag setter that then tail-calls the initializer with the global object */
GAME_FN(0x546330, THISCALL, void, PictureFactory_StaticDestruct, (void *self)) {
    uint8_t *flags = &GAME_VAR(uint8_t, 0x5f6df0);
    (void)self;

    if ((*flags & 1) == 0) {
        *flags = (uint8_t)(*flags | 1);
        CALL(PictureFactory_Destruct, (void *)0x5f6df8);
    }
}
