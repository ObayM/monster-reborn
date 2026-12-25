#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"

static int32_t sar8(int32_t value) {
    return (int32_t)(((uint32_t)value >> 8) | ((value < 0) ? 0xff000000u : 0u));
}

/* loads picture 0 by way of a slot in the original's frame and notes that it was just used */
static uint32_t load_picture(ImageList *pictures, int *slot)
{
    *slot = 0;
    VCALL(pictures->ref.obj, 0, slot);
    int i = *slot;
    VCALL(pictures, ASSETLIST_USE, i, -1);
    ((int *)((AssetList *)pictures)->age.data)[i] = 0;
    return (uint32_t)((OwnedPtr *)pictures->images.first)[i].ptr;
}

/* turns the label and draws its picture, scaled up and down by the turn */
GAME_FN(0x455ff0, THISCALL, uint32_t, SpinLabel_Draw, (uint8_t *self, uint32_t dst))
{
    struct {
        uint8_t unused_00[0x0c];
        int slot;
        int height;
        int width;
    } *frame = (void *)guest_frame();
    ImageList *pictures = (ImageList *)(self + 0x14);

    frame->slot = 0;
    FIELD(uint32_t, self, 0x10) = (FIELD(uint32_t, self, 0x10) + 4) & 0xff;
    VCALL(pictures->ref.obj, 0, &frame->slot);
    int i = frame->slot;
    VCALL(pictures, ASSETLIST_USE, i, -1);
    ((int *)((AssetList *)pictures)->age.data)[i] = 0;
    PICTURE_SIZE((uint32_t)((OwnedPtr *)pictures->images.first)[i].ptr, &frame->width, &frame->height);

    uint32_t counter = FIELD(uint32_t, self, 0x10);
    int scale = 0x100;
    if (counter < 0x40)
        scale = sar8(EASE(counter * 2 - 0x80));
    else if (counter > 0xc0)
        scale = sar8(EASE(counter * 2 + 0x80));

    uint32_t drawn = load_picture(pictures, &frame->slot);
    return DRAW_FADED(dst, drawn, 0x314 - frame->width, 0x24c - frame->height, scale, 0, 0);
}
