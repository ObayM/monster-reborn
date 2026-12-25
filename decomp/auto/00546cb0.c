#include "../decomp.h"

/* constructor: allocates a 4-byte object (vtable PictureFactory_Vtable) and stores it with an ownership flag */
GAME_FN(0x546cb0, THISCALL, uint32_t, PictureFactory_Construct, (uint32_t *self)) {
    uint32_t *obj = (uint32_t *)CALL(Mem_Alloc, 4);
    if (obj) {
        *obj = ADDR(PictureFactory_Vtable);
    } else {
        obj = NULL;
    }
    FIELD(uint8_t, self, 4) = (obj != NULL);
    FIELD(uint32_t *, self, 8) = obj;
    FIELD(uint32_t, self, 0) = ADDR(PictureFactoryHolder_Vtable);
    return (uint32_t)self;
}
