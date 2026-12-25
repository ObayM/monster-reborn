#include "../types/image_list.h"

/* Tears down the summon effect's layout and releases the shared card art lists with the last user. */
GAME_FN(0x44f8d0, THISCALL, uint32_t, SummonEffect_Destruct, (uint32_t this_)) {
    uint32_t layout = this_ + 0x28;
    uint32_t images;
    uint32_t text = FIELD(uint32_t, this_, 0xa8);

    if (text != 0) {
        uint8_t users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, layout, 0x80) = 0;
    FIELD(uint32_t, layout, 0x84) = 0;
    FIELD(uint32_t, layout, 0x88) = 0;
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);

    images = layout + 0x5c;
    CALL(OwnVec_Erase, images, FIELD(uint32_t, layout, 0x60), FIELD(uint32_t, layout, 0x64));
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, layout);

    FIELD(uint32_t, this_, 0x24) = ADDR(CardArt_Vtable);
    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        uint32_t art_list = (uint32_t)CardArt_FullList;
        if (art_list != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)art_list)[0x34 / 4], art_list, 1);
            CardArt_FullList = (Layout *)0;
        }
        art_list = (uint32_t)CardArt_MiniList;
        if (art_list != 0) {
            CALL_THIS(((uint32_t *)*(uint32_t *)art_list)[0x34 / 4], art_list, 1);
            CardArt_MiniList = (Layout *)0;
        }
    }
    return CALL(ScreenObject_Destruct, this_);
}
