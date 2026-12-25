#include "../decomp.h"

/* one-time flag setter that then destructs the global factory */
GAME_FN(0x546330, THISCALL, void, PictureFactory_StaticDestruct, (void *self)) {
    uint8_t *guard = &GAME_VAR(uint8_t, 0x5f6df0);
    (void)self;

    if ((*guard & 1) == 0) {
        *guard |= 1;
        CALL(PictureFactory_Destruct, &PictureFactory_Global);
    }
}
