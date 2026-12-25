#include "../decomp.h"

/* Tears down sub-object members: destroys the buttons array, releases refcounted buffer, frees vectors. */
GAME_FN(0x4625c0, THISCALL, uint32_t, SortPanel_Destruct, (uint8_t *self))
{
    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0xf0), 0xc8, 7, AT_Button_Destruct);

    uint8_t *entry = (uint8_t *)(uintptr_t)*(uint32_t *)(self + 0xe0);
    uint8_t *entry_end = (uint8_t *)(uintptr_t)*(uint32_t *)(self + 0xe4);
    while (entry != entry_end) {
        uint32_t *vtbl = *(uint32_t **)entry;
        CALL_THIS(vtbl[0], entry, 0);
        entry += 0x10;
    }

    CALL(Mem_Free, *(uint32_t *)(self + 0xe0));
    *(uint32_t *)(self + 0xe0) = 0;
    *(uint32_t *)(self + 0xe4) = 0;
    *(uint32_t *)(self + 0xe8) = 0;

    uint8_t *pictures = self + 0x10;

    uint32_t text = *(uint32_t *)(pictures + 0x80);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(uintptr_t)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(uintptr_t)(text - 1) = (uint8_t)(users - 1);
        }
    }
    *(uint32_t *)(pictures + 0x80) = 0;
    *(uint32_t *)(pictures + 0x84) = 0;
    *(uint32_t *)(pictures + 0x88) = 0;

    *(uint32_t *)(pictures + 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t *images = (uint32_t *)(pictures + 0x5c);
    uint32_t moved = CALL(Vector8_MoveObjects, images[2], images[2], images[1]);
    uint32_t old_end = images[2];
    CALL(OwnVec_DestroyRange, moved, old_end);
    images[2] = moved;

    uint32_t cur = images[1];
    while (cur != moved) {
        CALL(OwnedPtr_Delete, (uint8_t *)(uintptr_t)cur, 0);
        cur += 8;
    }

    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
