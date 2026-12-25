#include "../decomp.h"

/* destructor of the dashed selection rectangle: frees its picture, the shared layout tag, the layout it holds and the bases */
GAME_FN(0x463c00, THISCALL, uint32_t, SelectBox_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, self + 0xa4);

    uint32_t obj = *(uint32_t *)(self + 0x98);
    if (obj != 0) {
        uint8_t *users = (uint8_t *)(obj - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    *(uint32_t *)(self + 0x98) = 0;
    *(uint32_t *)(self + 0x9c) = 0;
    *(uint32_t *)(self + 0xa0) = 0;

    *(uint32_t *)(self + 0x18) = ADDR(ImageList_Vtable);
    uint32_t free_all = GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14);
    CALL_THIS(free_all, self + 0x18, 0x7fffffff);

    uint32_t first = *(uint32_t *)(self + 0x78);
    uint32_t last = *(uint32_t *)(self + 0x7c);
    CALL(OwnVec_DestroyRange, first, last);
    *(uint32_t *)(self + 0x7c) = first;

    uint32_t block = *(uint32_t *)(self + 0x78);
    CALL(Mem_Free, block);
    *(uint32_t *)(self + 0x78) = 0;
    *(uint32_t *)(self + 0x7c) = 0;
    *(uint32_t *)(self + 0x80) = 0;

    CALL(AssetList_Destruct, self + 0x18);
    return CALL(ScreenObject_Destruct, self + 0x4);
}
