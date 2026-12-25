#include "../types/screen_effect.h"

/* frees the layout's name and pictures, then gives up the shared card art lists if this was the last user */
GAME_FN(0x4523c0, THISCALL, uint32_t, FusionEffect_Destruct, (FusionEffect *self)) {
    uint8_t *name_text = (uint8_t *)FIELD(uint32_t, self, 0xb8);
    if (name_text != 0) {
        uint8_t refcount = name_text[-1];
        if (refcount == 0 || refcount == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            name_text[-1] = (uint8_t)(refcount - 1);
        }
    }

    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xbc) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;

    uint8_t *pictures = (uint8_t *)self + 0x38;
    FIELD(uint32_t, pictures, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t last = FIELD(uint32_t, pictures, 0x64);
    uint32_t first = FIELD(uint32_t, pictures, 0x60);
    uint8_t *images = pictures + 0x5c;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    FIELD(uint32_t, self, 0x34) = ADDR(CardArt_Vtable);

    uint32_t users = CardArt_Users - 1;
    CardArt_Users = users;
    if (users == 0) {
        uint8_t *obj = (uint8_t *)(uint32_t)CardArt_FullList;
        if (obj != 0) {
            uint32_t *vtable = *(uint32_t **)obj;
            CALL_THIS(vtable[0x0d], obj, 1);
            CardArt_FullList = (Layout *)0;
        }
        obj = (uint8_t *)(uint32_t)CardArt_MiniList;
        if (obj != 0) {
            uint32_t *vtable = *(uint32_t **)obj;
            CALL_THIS(vtable[0x0d], obj, 1);
            CardArt_MiniList = (Layout *)0;
        }
    }

    return CALL(ScreenObject_Destruct, self);
}
