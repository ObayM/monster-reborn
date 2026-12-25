#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/side_balance.h"

/* how far a panel of the given width is still away, time counts from the start of its slide */
static int32_t SlideOffset(int32_t time, int32_t *width)
{
    int32_t angle = (int32_t)((uint32_t)time << 7) / 10;
    if (angle >= 0x80)
        angle = 0x80;
    int32_t full = *width;
    return (FIELD(int32_t, Math_Cosines, ((angle - 0x80) & 0x1ff) * 4) * full) >> 16;
}

/* has the list load picture number *slot and returns it. loader is pictures->list.ref.obj */
static Surface *LoadPicture(Layout *pictures, void *loader, uint32_t *slot)
{
    VCALL(loader, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    ((int32_t *)((AssetList *)pictures)->age.data)[*slot] = 0;
    return (Surface *)((OwnedPtr *)pictures->list.images.first)[*slot].ptr;
}

/* Draws one of the pictures in the slots around the balance panels. */
static void DrawBalanceSlot(SideBalance *self, uint32_t target, uint32_t *slot, uint32_t number, uint32_t draw,
                            uint32_t x, uint32_t y)
{
    void *loader = self->pictures.list.ref.obj;
    *slot = number;
    Surface *picture = LoadPicture(&self->pictures, loader, slot);
    VCALL(target, draw, picture, x, y, 0, 0, 0);
}

/* Draws the sliding balance panels, their four slots and the balance number. */
GAME_FN(0x476e80, THISCALL, uint32_t, SideBalance_Draw, (SideBalance *self, uint32_t target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *width = (int32_t *)(frame + 0x0c);
    int32_t *height = (int32_t *)(frame + 0x10);
    uint32_t *slot = (uint32_t *)(frame + 0x18);

    int32_t balance = self->balance;
    uint32_t number;
    if (balance > 0)
        number = 2;
    else if (balance < 0)
        number = 4;
    else
        number = 3;
    uint32_t panel = CALL(ImageList_Get, &self->pictures, number);
    VCALL(panel, SURFACE_GET_SIZE, width, height);
    VCALL(&self->panels[0], SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
    VCALL(&self->panels[1], SURFACE_SET_KEY_FROM_PIXEL, 0, 0);

    if (self->previous != 0) {
        int32_t offset = SlideOffset(self->time, width);
        int32_t x = offset - *width + 800;
        VCALL(target, SURFACE_COPY_KEYED, &self->panels[self->back], x, 0x127, 0, 0, 0);
    }
    if (self->balance != 0) {
        int32_t elapsed = self->time - 15;
        int32_t x = 800 - SlideOffset(elapsed > 0 ? elapsed : 0, width);
        VCALL(target, SURFACE_COPY_KEYED, &self->panels[self->front], x, 0x127, 0, 0, 0);
    }

    DrawBalanceSlot(self, target, slot, 9, 0x4c, 0x2ea, 0x139);
    DrawBalanceSlot(self, target, slot, 0xa, 0x4c, 0x2b0, 0x13e);
    DrawBalanceSlot(self, target, slot, 0xb, 0x4c, 0x2b0, 0x1e0);
    DrawBalanceSlot(self, target, slot, 8, SURFACE_COPY_KEYED, 0x2e7, 0x13e);

    if (self->balance != 0) {
        self->numbers[0].x = 0x2f5;
        self->numbers[0].y = 0x153;
        VCALL(&self->numbers[0], SCREEN_OBJECT_DRAW, target);
    }

    if (self->time != 0x100)
        self->time++;
    return self->time;
}
