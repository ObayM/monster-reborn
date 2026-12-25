#include "../types/asset_list.h"
#include "../types/place_marks.h"
#include "../types/surface.h"

/* arithmetic shift right */
static int32_t Sar32(int32_t v, unsigned n) {
    if (v < 0) {
        return (int32_t)~((~(uint32_t)v) >> n);
    }
    return (int32_t)((uint32_t)v >> n);
}

/* division by a power of two that rounds towards zero */
static int32_t DivPow2(int32_t v, unsigned n) {
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        u += (1 << n) - 1;
    }
    return Sar32((int32_t)u, n);
}

/* one entry of the cosine table: 1 is 0x10000, a full turn is 0x200 entries */
static int32_t Cosine(uint32_t idx) {
    return *(int32_t *)(uintptr_t)(ADDR(Math_Cosines) + ((idx & 0x1ff) << 2));
}

/* slots of our own frame */
typedef struct TributeFrame {
    uint8_t unused[0x10];
    int32_t scale;      /* 0x10  later the time of the spark being drawn */
    int32_t blend;      /* 0x14  also the number of the first picture drawn */
    int32_t number;     /* 0x18  of the other pictures */
    int32_t sparks;     /* 0x1c  left to draw */
    int32_t height;     /* 0x20  of a spark's picture */
    int32_t width;      /* 0x24 */
} TributeFrame;

/* the steps of picture() of pictures.h, written out so the stack is used as in the original */
#define PICTURE_USED(pictures, index) ((int32_t *)((AssetList *)(pictures))->age.data)[index] = 0
#define LOADED_PICTURE(pictures, index) (uint32_t)((OwnedPtr *)(pictures)->list.images.first)[index].ptr

/* draws the tribute mark: the dissolving card, two spinning copies of it, the ring of light and eight sparks
 * falling around the card */
GAME_FN(0x4870b0, THISCALL, void, TributeMark_Draw, (TributeMark *self, Surface *target)) {
    TributeFrame *frame = (TributeFrame *)guest_frame();
    int32_t elapsed = self->time - 0x80;

    if (elapsed > 0) {
        int32_t blend = Sar32(Cosine(elapsed - 0x80), 8);
        frame->blend = blend;
        if (blend > 0xff) {
            frame->blend = 0xff;
            blend = 0xff;
        }

        if (elapsed < 0x80) {
            frame->blend = 0;
            VCALL(self->pictures.list.ref.obj, 0, &frame->blend);

            uint32_t index = frame->blend;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            PICTURE_USED(&self->pictures, index);

            uint32_t spot = self->spot;
            uint32_t sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, self->x, self->y, (spot >> 14 & 1) << 7, 0x10000, 0x10000,
                 blend);
        } else {
            int32_t turned = self->spot >> 14 & 1;
            int32_t angle = (turned - 3) * 0x80 + 3 * elapsed;
            frame->scale = (0x180 - elapsed) << 8;
            frame->number = 0;
            VCALL(self->pictures.list.ref.obj, 0, &frame->number);

            uint32_t index = frame->number;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            PICTURE_USED(&self->pictures, index);

            uint32_t sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, self->x, self->y, angle - DivPow2(elapsed - 0x80, 1),
                 frame->scale, frame->scale, DivPow2(blend, 1));

            uint32_t object = (uint32_t)self->pictures.list.ref.obj;
            uint32_t vtbl = FIELD(uint32_t, object, 0);
            frame->number = 0;
            CALL_THIS(FIELD(uint32_t, vtbl, 0), object, &frame->number);

            index = frame->number;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            int32_t scale = frame->scale;
            PICTURE_USED(&self->pictures, index);

            sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, self->x, self->y, angle, scale, scale, blend);
        }
    }

    {
        int32_t ring_blend;

        if (elapsed < 0) {
            uint32_t time = self->time;
            int32_t c = Cosine(elapsed);
            frame->scale = time << 9;
            self->angle += Sar32((int32_t)((uint32_t)c << 2), 16);
            ring_blend = Sar32((int32_t)((uint32_t)c << 7), 16);
        } else if (elapsed == 0) {
            frame->scale = 0x10000;
            self->angle += 4;
            ring_blend = 0x80;
        } else {
            int32_t half = DivPow2(elapsed, 1);
            int32_t term = Sar32((int32_t)((uint32_t)Cosine(half - 0x80) << 2), 16);
                        self->angle += term + 4;
            if (elapsed < 0x80)
                frame->scale = 0x10000;
            else
                frame->scale = elapsed << 9;

            int32_t c = Cosine(half);
            ring_blend = Sar32((int32_t)((uint32_t)c * 0xb0), 16);
        }

        {
            frame->number = 1;
            VCALL(self->pictures.list.ref.obj, 0, &frame->number);

            uint32_t index = frame->number;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            int32_t scale = frame->scale;
            PICTURE_USED(&self->pictures, index);

            int32_t y = self->y;
            int32_t x = self->x;
            uint32_t sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, x, y, -self->angle, scale, scale, ring_blend);
        }
    }

    if (elapsed > 0) {
        uint32_t object = (uint32_t)self->pictures.list.ref.obj;
        uint32_t vtbl = FIELD(uint32_t, object, 0);
        frame->number = 2;
        CALL_THIS(FIELD(uint32_t, vtbl, 0), object, &frame->number);

        uint32_t index = frame->number;
        VCALL(&self->pictures, ASSETLIST_USE, index, -1);

        PICTURE_USED(&self->pictures, index);

        uint32_t first = LOADED_PICTURE(&self->pictures, index);
        VCALL(first, SURFACE_GET_SIZE, &frame->width, &frame->height);

        int32_t blend = Sar32(Cosine(elapsed - 0x80), 8);
        frame->blend = blend;
        if (blend > 0xff)
            frame->blend = 0xff;

        int32_t *spark = &self->ring[0][0];
        frame->scale = elapsed;
        frame->sparks = 8;
        uint32_t left = 8;

        while (left != 0) {
            int32_t step = DivPow2(elapsed, 3);

            if (elapsed >= 0) {
                frame->number = (step & 1) + 2;

                VCALL(self->pictures.list.ref.obj, 0, &frame->number);

                uint32_t number = frame->number;
                VCALL(&self->pictures, ASSETLIST_USE, number, -1);

                PICTURE_USED(&self->pictures, number);

                int32_t alpha = frame->blend;
                int32_t drop = DivPow2(step * step, 4);

                int32_t y = spark[1] - drop - DivPow2(frame->height, 1);
                int32_t x = spark[0] - DivPow2(frame->width, 1);

                uint32_t sprite = LOADED_PICTURE(&self->pictures, number);
                VCALL(target, SURFACE_ADD_MIX_KEYED, sprite, x, y, alpha, 0, 0, 0);
            }

            elapsed = frame->scale - 0x10;
            spark += 2;
            left = frame->sparks - 1;
            frame->scale = elapsed;
            frame->sparks = left;
        }
    }
}
