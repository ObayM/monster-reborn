#include "../decomp.h"

/* resets vtable pointer, then frees the owned sub-object if the flag at +4 is set */
GAME_FN(0x546ce0, THISCALL, void, PictureFactory_Destruct, (uint8_t *self))
{
    *(uint32_t *)self = ADDR(PictureFactoryHolder_Vtable);
    if (self[4] != 0) {
        CALL(Mem_Free, *(uint32_t *)(self + 8));
    }
}
