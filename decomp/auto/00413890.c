#include "../decomp.h"

/* constructor that installs vtable ImageList_Vtable and initializes fields */
GAME_FN(0x413890, THISCALL, uint32_t, ImageList_Construct, (uint32_t self)) {
    uint8_t high;

    CALL(AssetList_Construct, self);
    high = (uint8_t)(self >> 24);
    *(uint8_t *)(self + 0x5c) = high;
    *(uint32_t *)(self + 0x60) = 0;
    *(uint32_t *)(self + 0x64) = 0;
    *(uint32_t *)(self + 0x68) = 0;
    *(uint8_t *)(self + 0x6c) = 0;
    *(uint32_t *)(self + 0x78) = 0;
    *(uint32_t *)(self + 0x74) = 0;
    *(uint32_t *)(self + 0x70) = 0;
    *(uint32_t *)(self) = ADDR(ImageList_Vtable);
    return self;
}
