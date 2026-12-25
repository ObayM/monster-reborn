#include "../pictures.h"

/* constructor for the duel effect coin object */
GAME_FN(0x4571d0, THISCALL, uint32_t, CoinEffect_Construct, (uint8_t *self, uint32_t place, uint32_t pos_y, uint32_t pos_z, uint32_t pos_x)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *layout = self + 0x28;

    CALL(ScreenObject_Construct, self, 1);
    *(uint32_t *)(frame + 0x18) = (uint32_t)layout;
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, layout + 0x5c);

    *(uint32_t *)(layout + 0x00) = ADDR(ImageList_Vtable);
    *(uint8_t  *)(layout + 0x6c) = 0;
    *(uint32_t *)(layout + 0x78) = 0;
    *(uint32_t *)(layout + 0x74) = 0;
    *(uint32_t *)(layout + 0x70) = 0;

    *(uint8_t *)(layout + 0x7c) = (uint8_t)place;
    CALL(String_Tidy, layout + 0x7c, 0);

    *(uint32_t *)(layout + 0x00) = ADDR(Layout_Vtable);
    CALL(Surface_Construct, self + 0xb4);

    *(uint32_t *)(self + 0x00) = ADDR(CoinEffect_Vtable);

    uint32_t file = CALL(String_Construct, frame + 0x38, STR(0x5eba6c, "duel/effect/coin.txt"), frame + 0x12);
    *(uint32_t *)(frame + 0x18) = file;

    uint32_t prefix = CALL(String_Construct, frame + 0x28, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    uint32_t file_ref = *(uint32_t *)(frame + 0x18);
    uint32_t path[4];
    CALL(String_Concat, path, prefix, file_ref);

    CALL_THIS(*(uint32_t *)*(uint32_t *)layout, layout, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, frame + 0x28, 1);
    CALL(String_Tidy, frame + 0x38, 1);

    *(uint32_t *)(self + 0x0c) = 0x110;
    *(uint32_t *)(self + 0x10) = 0xffffff80;

    uint32_t packed = *(uint16_t *)place;
    uint32_t player = packed & 1u;
    uint32_t area = (packed >> 1) & 0x1fu;
    uint32_t card_index = (packed >> 6) & 0xffu;

    uint64_t pos = CALL64(Place_GetScreenPos, player, area, card_index);
    *(uint32_t *)(self + 0x20) = (uint32_t)pos;
    *(uint32_t *)(self + 0x24) = (uint32_t)(pos >> 32);
    *(uint32_t *)(self + 0x18) = pos_y;
    *(uint32_t *)(self + 0x14) = pos_x;
    *(uint32_t *)(self + 0x1c) = pos_z;

    uint32_t tag = *(uint32_t *)(layout + 0x50);
    *(uint32_t *)(frame + 0x58) = 0;
    uint32_t tag_vtbl = *(uint32_t *)tag;
    CALL_THIS(*(uint32_t *)tag_vtbl, tag, frame + 0x58);

    uint32_t image_index = *(uint32_t *)(frame + 0x58);
    uint32_t layout_vtbl = *(uint32_t *)layout;
    CALL_THIS(*(uint32_t *)(layout_vtbl + 8), layout, image_index, 0xffffffffu);

    /* the call picked an image and left its slot in frame + 0x58, read it back */
    uint32_t flags = *(uint32_t *)(layout + 0x28);
    image_index = *(uint32_t *)(frame + 0x58);
    *(uint32_t *)(flags + image_index * 4) = 0;

    uint32_t images = *(uint32_t *)(layout + 0x60);
    uint32_t picture = *(uint32_t *)(images + image_index * 8 + 4);
    uint32_t picture_vtbl = *(uint32_t *)picture;
    CALL_THIS(*(uint32_t *)(picture_vtbl + 0x38), picture, frame + 0x14, frame + 0x1c);

    int32_t width = *(int32_t *)(frame + 0x14);
    uint32_t names = *(uint32_t *)(self + 0x30);
    int32_t count = *(int32_t *)(names + 4);
    int32_t frame_width = width / count;
    uint32_t height = *(uint32_t *)(frame + 0x1c);
    *(uint32_t *)(frame + 0x14) = (uint32_t)frame_width;

    uint32_t surface_vtbl = *(uint32_t *)(self + 0xb4);
    CALL_THIS(*(uint32_t *)(surface_vtbl + 0x68), self + 0xb4, (uint32_t)frame_width, height, 1);

    *(uint8_t *)(self + 0x12e) = 1;
    return (uint32_t)self;
}
