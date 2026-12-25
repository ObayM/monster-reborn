#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"

static uint32_t sar16(uint32_t value)
{
    return (value >> 16) | ((value & 0x80000000u) ? 0xffff0000u : 0u);
}

/* Advances the label's slide and draws its picture once the slide passes the threshold. */
GAME_FN(0x456360, THISCALL, uint32_t, LayerLabel_Draw, (uint8_t *self, uint32_t canvas))
{
    volatile uint32_t slot;
    volatile uint32_t height = ORIG_STACK(uint32_t, 0x0c);
    volatile uint32_t width = ORIG_STACK(uint32_t, 0x10);
    uint32_t waiting = 0;
    if (CALL(Net_IsWaiting) && !CALL(DuelField_IsBusy))
        waiting = 1;
    FIELD(uint32_t, self, 0x10) = waiting;

    int32_t slide = FIELD(int32_t, self, 0x14);
    if (waiting) {
        if (slide < 0x100)
            FIELD(int32_t, self, 0x14) = slide + 4;
    } else if (slide > 0) {
        FIELD(int32_t, self, 0x14) = slide - 4;
    }
    slide = FIELD(int32_t, self, 0x14);
    if (slide <= 0xe0)
        return slide;

    uint32_t angle = slide * 8u - 0x700u;
    ImageList *pictures = (ImageList *)(self + 0x18);
    uint32_t loader = (uint32_t)pictures->ref.obj;
    slot = 1;
    VCALL(loader, 0, &slot);
    int number = slot;
    VCALL(pictures, ASSETLIST_USE, number, -1);
    ((int *)((AssetList *)pictures)->age.data)[number] = 0;
    PICTURE_SIZE((uint32_t)((OwnedPtr *)pictures->images.first)[number].ptr, &width, &height);

    loader = (uint32_t)pictures->ref.obj;
    uint32_t center = GAME_VAR(uint32_t, 0x5db570);
    slot = 1;
    uint32_t cosine = EASE((int32_t)angle / 2 - 0x80);
    VCALL(loader, 0, &slot);
    number = slot;
    VCALL(pictures, ASSETLIST_USE, number, -1);
    ((int *)((AssetList *)pictures)->age.data)[number] = 0;

    uint32_t x = center - (int32_t)width / 2;
    uint32_t y = sar16((height + 0x10) * cosine) - height;
    void *drawn = ((OwnedPtr *)pictures->images.first)[number].ptr;
    return VCALL(canvas, 0x4c, drawn, x, y, 0, 0, 0);
}
