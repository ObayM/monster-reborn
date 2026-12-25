#include "../types/image_list.h"
#include "../types/surface.h"

/* releases the effect's string and empties its picture vector, then cleans up the image list member and the base object */
GAME_FN(0x458350, THISCALL, uint32_t, BoardEffect_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, (Surface *)(self + 0xb0));

    uint32_t text = *(uint32_t *)(self + 0xa4);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    *(uint32_t *)(self + 0xa4) = 0;
    *(uint32_t *)(self + 0xa8) = 0;
    *(uint32_t *)(self + 0xac) = 0;

    ImageList *list = (ImageList *)(self + 0x24);
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint32_t first = *(uint32_t *)(self + 0x84);
    uint32_t last = *(uint32_t *)(self + 0x88);
    for (uint32_t item = first; item != last; item += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)item, 0);
    }
    *(uint32_t *)(self + 0x88) = first;
    for (uint32_t item = *(uint32_t *)(self + 0x84); item != first; item += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)item, 0);
    }

    CALL(Mem_Free, *(uint32_t *)(self + 0x84));
    *(uint32_t *)(self + 0x84) = 0;
    *(uint32_t *)(self + 0x88) = 0;
    *(uint32_t *)(self + 0x8c) = 0;

    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}
