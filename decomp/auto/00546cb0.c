#include "../decomp.h"

/* constructor: allocates a 4-byte object (vtable PictureFactory_Vtable) and stores it with an ownership flag */
GAME_FN(0x546cb0, THISCALL, uint32_t, PictureFactory_Construct, (uint32_t *self))
{
    uint32_t *factory = (uint32_t *)CALL(Mem_Alloc, 4);
    if (factory) *factory = ADDR(PictureFactory_Vtable);
    else factory = NULL;
    FIELD(uint8_t, self, 4) = (factory != NULL);
    FIELD(uint32_t *, self, 8) = factory;
    *self = ADDR(PictureFactoryHolder_Vtable);
    return (uint32_t)self;
}
