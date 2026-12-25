#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../pictures.h"

/* constructor for the duel effect coin object */
GAME_FN(0x4571d0, THISCALL, uint32_t, CoinEffect_Construct,
        (uint8_t *self, uint32_t place, uint32_t pos_y, uint32_t pos_z, uint32_t pos_x))
{
    struct {
        uint8_t unused_00[0x12];
        uint8_t file_alloc;
        uint8_t folder_alloc;
        int width;
        uint32_t held;          /* the layout, then the file name's string */
        int height;
        uint8_t unused_20[8];
        uint32_t folder[4];
        uint32_t file[4];
        uint8_t unused_48[0x10];
        int picture;
    } *frame = (void *)guest_frame();
    Layout *pictures = (Layout *)(self + 0x28);
    Surface *canvas = (Surface *)(self + 0xb4);
    CardSpot *spot = (CardSpot *)place;

    CALL(ScreenObject_Construct, self, 1);
    frame->held = (uint32_t)pictures;
    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)place;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    CALL(Surface_Construct, canvas);
    FIELD(uint32_t, self, 0) = ADDR(CoinEffect_Vtable);

    frame->held = CALL(String_Construct, frame->file, STR(0x5eba6c, "duel/effect/coin.txt"), &frame->file_alloc);
    uint32_t folder = CALL(String_Construct, frame->folder, STR(0x5eb5e0, "Mege/y/"), &frame->folder_alloc);
    uint32_t file = frame->held;
    uint32_t path[4];
    CALL(String_Concat, path, folder, file);
    VCALL(&pictures->list, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, frame->folder, 1);
    CALL(String_Tidy, frame->file, 1);

    FIELD(uint32_t, self, 0x0c) = 0x110;
    FIELD(int32_t, self, 0x10) = -0x80;
    uint64_t at = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    FIELD(uint32_t, self, 0x20) = (uint32_t)at;
    FIELD(uint32_t, self, 0x24) = (uint32_t)(at >> 32);
    FIELD(uint32_t, self, 0x18) = pos_y;
    FIELD(uint32_t, self, 0x14) = pos_x;
    FIELD(uint32_t, self, 0x1c) = pos_z;

    uint32_t tag = (uint32_t)pictures->list.ref.obj;
    frame->picture = 0;
    VCALL(tag, 0, &frame->picture);
    VCALL(&pictures->list, ASSETLIST_USE, frame->picture, -1);
    int i = frame->picture;
    ((int *)((AssetList *)&pictures->list)->age.data)[i] = 0;
    uint32_t shown = (uint32_t)((OwnedPtr *)pictures->list.images.first)[i].ptr;
    PICTURE_SIZE(shown, &frame->width, &frame->height);

    /* the picture is a strip of as many frames as the table's first line says */
    int frame_width = frame->width / ((AssetList *)&pictures->list)->entries[0].priority;
    int height = frame->height;
    frame->width = frame_width;
    VCALL(canvas, SURFACE_CREATE_CLEARED, frame_width, height, 1);
    canvas->keep_pixels = 1;
    return (uint32_t)self;
}
