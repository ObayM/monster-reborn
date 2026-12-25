#include "../decomp.h"

/* releases the layout's name text, empties its picture vector and cleans up the base class part */
GAME_FN(0x415460, THISCALL, uint32_t, BustUpStart_DestructBase, (uint8_t *self)) {
    uint8_t *pictures = self + 0x18;    /* the Layout */
    uint32_t text = *(uint32_t *)(self + 0x98);   /* pictures.name.text */

    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }

    *(uint32_t *)(self + 0x98) = 0;     /* pictures.name.text */
    *(uint32_t *)(self + 0x9c) = 0;     /* pictures.name.length */
    *(uint32_t *)(self + 0xa0) = 0;     /* pictures.name.room */
    *(uint32_t *)(self + 0x18) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t begin = *(uint32_t *)(pictures + 0x60);   /* pictures.list.images.first */
    uint32_t end = *(uint32_t *)(pictures + 0x64);     /* pictures.list.images.last */

    for (uint32_t entry = begin; entry != end; entry += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)entry, 0);
    }

    *(uint32_t *)(pictures + 0x64) = begin;

    uint32_t first = *(uint32_t *)(pictures + 0x60);
    for (uint32_t entry = first; entry != begin; entry += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)entry, 0);
    }

    uint32_t block = *(uint32_t *)(pictures + 0x60);
    CALL(Mem_Free, block);

    *(uint32_t *)(pictures + 0x60) = 0;
    *(uint32_t *)(pictures + 0x64) = 0;
    *(uint32_t *)(pictures + 0x68) = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
