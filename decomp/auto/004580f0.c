#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../types/duel.h"
#include "../pictures.h"

/* One letter of the Destiny Board appearing. */
GAME_FN(0x4580f0, THISCALL, uint32_t *, BoardEffect_Construct,
        (uint32_t *self, int32_t letter_index, CardSpot *spot, uint32_t variant))
{
    Layout *pictures = (Layout *)((uint8_t *)self + 0x24);
    Surface *canvas = (Surface *)((uint8_t *)self + 0xb0);

    CALL(ScreenObject_Construct, self, 1);
    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, &ORIG_STACK(uint8_t, 0x12));
    pictures->list.vtbl = ADDR(Layout_Vtable);
    CALL(Surface_Construct, canvas);
    self[0] = ADDR(BoardEffect_Vtable);

    uint64_t at = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    self[7] = (uint32_t)at;
    self[8] = (uint32_t)(at >> 32);

    uint32_t file[4];
    uint32_t folder[4];
    uint32_t path[4];
    uint32_t file_string = CALL(String_Construct, file, STR(0x5ebe2c, "duel/effect/vija.txt"), &ORIG_STACK(uint8_t, 0x12));
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &ORIG_STACK(uint8_t, 0x13));
    CALL(String_Concat, path, folder_string, file_string);
    VCALL(&pictures->list, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    int32_t column = letter_index % 5;
    uint8_t letter = (uint8_t)variant;
    FIELD(uint8_t, self, 0x18) = letter;
    FIELD(int32_t, self, 0x14) = column;
    if (letter == 0)
        FIELD(int32_t, self, 0x10) = -4;
    else
        FIELD(int32_t, self, 0x10) = -4 - column * 0x48;
    self[2] = 3;
    if (spot->place == PLACE_HAND)
        self[3] = (spot->index << 4) + 0x201;
    else
        self[3] = 0x120;

    int number = 3;
    int32_t width;
    int32_t height;
    PICTURE_SIZE(picture(&pictures->list, &number), &width, &height);
    width /= ((AssetList *)&pictures->list)->entries[3].priority / 1000;
    VCALL(canvas, SURFACE_CREATE_CLEARED, width, height, 1);
    canvas->keep_pixels = 1;

    CALL(Sound_Play, 0x10000022 + (letter != 0), 0);
    return self;
}
