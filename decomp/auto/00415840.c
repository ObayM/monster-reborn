#include "../types/asset_list.h"
#include "../types/bust_up.h"
#include "../pictures.h"
#include "../types/surface.h"

/* Draws the start cut-in: the second picture slides in, a third or fourth is laid on it, and after a long
 * while it ends itself. */
GAME_FN(0x415840, THISCALL, void, BustUpStart_Draw, (BustUpStart *self, uint32_t target))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *game = (uint8_t *)Game_Instance;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)self;

    if (FIELD(uint32_t, game, 0x3b4) == 0) {
        uint32_t surface = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, game, 0x3b0), 4), game + 0x3b0);
        if (surface != 0) {
            FIELD(uint32_t, game, 0x3b4) = surface;
            FIELD(uint8_t *, game, 0x3bc) = game + 0x3b0;
            FIELD(uint8_t *, game, 0x3b8) = game + 0x3b0;
        }
        VCALL(FIELD(uint32_t, game, 0x3b4), SURFACE_CREATE_CLEARED, 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, game, 0x3b4), 0x7a) = 1;
    }
    VCALL(target, SURFACE_DRAW, FIELD(uint32_t, game, 0x3b4), 0, 0, 0, 0, 0);
    PICTURE_SIZE(CALL(ImageList_Get, &self->pictures, 2), frame + 0x18, frame + 0x20);

    /* a layout entry's number holds its position, x * 1000 + y */
    int32_t anchor = ((AssetEntry *)self->pictures.list.names)[2].priority;
    int32_t slide = self->time - 0x40;
    if (slide > 0x20) slide = 0x20;
    FIELD(int32_t, frame, 0x28) = anchor;
    int32_t width = FIELD(int32_t, frame, 0x18);
    int32_t moved = slide * width;
    /* moved >> 5, written out the way it was compiled */
    int32_t step = (int32_t)(((uint32_t)moved >> 5) | (moved < 0 ? 0xf8000000 : 0));
    int32_t left = anchor / 1000 + step - width;
    FIELD(int32_t, frame, 0x14) = anchor % 1000;

    if (self->time <= 0x80) {
        void *helper = self->pictures.list.ref.obj;
        FIELD(uint32_t, frame, 0x28) = 2;
        VCALL(helper, 0, frame + 0x28);
        VCALL(&self->pictures, ASSETLIST_USE, FIELD(uint32_t, frame, 0x28), 0xffffffffu);
        FIELD(uint32_t *, self, 0x40)[FIELD(uint32_t, frame, 0x28)] = 0;
        uint32_t y = FIELD(uint32_t, frame, 0x14);
        uint8_t *pictures = self->pictures.list.images.first;
        uint32_t shown = FIELD(uint32_t, pictures, FIELD(uint32_t, frame, 0x28) * 8 + 4);
        DRAW_PICTURE(target, shown, left, y, 0);
    }

    if (self->time >= 0x80) {
        uint32_t index = (self->time != 0x80) + 3;
        int32_t spot = FIELD(int32_t, self->pictures.list.names, index * 8 + 4);
        FIELD(int32_t, frame, 0x28) = spot;
        if (spot != 0) {
            void *helper = self->pictures.list.ref.obj;
            FIELD(uint32_t, frame, 0x10) = index;
            VCALL(helper, 0, frame + 0x10);
            VCALL(&self->pictures, ASSETLIST_USE, FIELD(uint32_t, frame, 0x10), 0xffffffffu);
            FIELD(uint32_t *, self, 0x40)[FIELD(uint32_t, frame, 0x10)] = 0;
            spot = FIELD(int32_t, frame, 0x28);
            uint32_t y = spot % 1000 + FIELD(uint32_t, frame, 0x14);
            uint8_t *pictures = self->pictures.list.images.first;
            uint32_t x = spot / 1000 + left;
            uint32_t shown = FIELD(uint32_t, pictures, FIELD(uint32_t, frame, 0x10) * 8 + 4);
            DRAW_PICTURE(target, shown, x, y, 0);
        }
    }

    int32_t time = self->time;
    /* time / 8, rounding toward zero */
    uint32_t blink = ((uint32_t)(time + (time < 0 ? 7 : 0)) >> 3) & 3;
    if (blink != 0 && time < 0x10000) {
        uint32_t index = BustUpStart_FrameTable[blink];
        uint32_t names = self->pictures.list.names;
        FIELD(uint32_t, frame, 0x10) = index;
        int32_t spot = FIELD(int32_t, names, index * 8 + 4);
        void *helper = self->pictures.list.ref.obj;
        FIELD(int32_t, frame, 0x28) = spot;
        VCALL(helper, 0, frame + 0x10);
        VCALL(&self->pictures, ASSETLIST_USE, FIELD(uint32_t, frame, 0x10), 0xffffffffu);
        FIELD(uint32_t *, self, 0x40)[FIELD(uint32_t, frame, 0x10)] = 0;

        uint32_t y = spot % 1000 + FIELD(uint32_t, frame, 0x14);
        uint32_t vtbl = FIELD(uint32_t, target, 0);
        uint32_t x = FIELD(int32_t, frame, 0x28) / 1000 + left;
        FIELD(uint32_t, frame, 0x28) = vtbl;
        uint8_t *pictures = self->pictures.list.images.first;
        uint32_t shown = FIELD(uint32_t, pictures, FIELD(uint32_t, frame, 0x10) * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, frame, 0x28), 8), target, shown, x, y, 0, 0, 0);
    }

    if (self->time >= 0x10100) {
        self->active = 0;
        if (DuelTransition_Instance != 0) FIELD(uint8_t, DuelTransition_Instance, 5) = 0;
    }
}
