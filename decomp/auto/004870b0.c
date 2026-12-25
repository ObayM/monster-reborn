#include "../pictures.h"
#include "../types/place_marks.h"

/* draws the tribute mark: the dissolving card, two spinning copies of it, the ring of light and eight sparks falling around the card */
static int32_t sar32(int32_t v, unsigned n) {
    if (v < 0) {
        return (int32_t)~((~(uint32_t)v) >> n);
    }
    return (int32_t)((uint32_t)v >> n);
}

/* division by a power of two that rounds towards zero */
static int32_t div_pow2(int32_t v, unsigned n) {
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        u += (1u << n) - 1u;
    }
    return sar32((int32_t)u, n);
}

/* one entry of the cosine table: 1 is 0x10000, a full turn is 0x200 entries */
static int32_t cosine(uint32_t idx) {
    return *(int32_t *)(uintptr_t)(ADDR(Math_Cosines) + ((idx & 0x1ffu) << 2));
}

GAME_FN(0x4870b0, THISCALL, void, TributeMark_Draw, (TributeMark *self, void *target)) {
    /* slots of our own frame, reused for different things: 0x10 the picture scale and later
     * the ring time, 0x14 the blend and the first picture choice, 0x18 the later picture
     * choices, 0x1c the spark count, 0x20 and 0x24 the ring picture's height and width */
    uint8_t *fr = (uint8_t *)guest_frame();
    int32_t elapsed = self->time - 0x80;

    if (elapsed > 0) {
        int32_t blend = sar32(cosine((uint32_t)(elapsed - 0x80)), 8);
        *(int32_t *)(fr + 0x14) = blend;
        if (blend > 0xff) {
            *(int32_t *)(fr + 0x14) = 0xff;
            blend = 0xff;
        }

        if (elapsed < 0x80) {
            uint32_t object;
            uint32_t vtbl;
            uint32_t index;
            uint32_t layout_vtbl;
            uint32_t flags_base;
            uint32_t images;
            uint32_t picture;
            uint32_t spot;

            *(int32_t *)(fr + 0x14) = 0;
            object = (uint32_t)self->pictures.list.ref.obj;
            vtbl = *(uint32_t *)(uintptr_t)object;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)object,
                      (void *)(fr + 0x14));

            index = *(uint32_t *)(fr + 0x14);
            layout_vtbl = *(uint32_t *)&self->pictures;
            CALL_THIS(*(uint32_t *)(uintptr_t)(layout_vtbl + 8),
                      &self->pictures.list, index, 0xffffffffu);

            flags_base = FIELD(uint32_t, &self->pictures.list, 0x28);
            *(uint32_t *)(uintptr_t)(flags_base + index * 4u) = 0;

            spot = (uint32_t)self->spot;
            images = *(uint32_t *)&self->pictures.list.images.first;
            picture = *(uint32_t *)(uintptr_t)(images + index * 8u + 4u);

            CALL(Sprite_DrawBlendedRotated, target, picture,
                 *(uint32_t *)&self->x,
                 *(uint32_t *)&self->y,
                 ((spot & 0x4000u) >> 14) << 7,
                 0x10000u, 0x10000u, (uint32_t)blend);
        } else {
            uint32_t spot = (uint32_t)self->spot;
            int32_t flip = (int32_t)((spot & 0x4000u) >> 14);
            int32_t angle = (flip - 3) * 0x80 + 3 * elapsed;
            uint32_t object;
            uint32_t vtbl;
            uint32_t index;
            uint32_t layout_vtbl;
            uint32_t flags_base;
            uint32_t images;
            uint32_t picture;
            int32_t adjusted;
            uint32_t scale;

            *(uint32_t *)(fr + 0x10) = (uint32_t)(0x180 - elapsed) << 8;
            *(uint32_t *)(fr + 0x18) = 0;

            object = (uint32_t)self->pictures.list.ref.obj;
            vtbl = *(uint32_t *)(uintptr_t)object;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)object,
                      (void *)(fr + 0x18));

            index = *(uint32_t *)(fr + 0x18);
            layout_vtbl = *(uint32_t *)&self->pictures;
            CALL_THIS(*(uint32_t *)(uintptr_t)(layout_vtbl + 8),
                      &self->pictures.list, index, 0xffffffffu);

            flags_base = FIELD(uint32_t, &self->pictures.list, 0x28);
            *(uint32_t *)(uintptr_t)(flags_base + index * 4u) = 0;

            images = *(uint32_t *)&self->pictures.list.images.first;
            picture = *(uint32_t *)(uintptr_t)(images + index * 8u + 4u);
            adjusted = angle - div_pow2(elapsed - 0x80, 1);

            CALL(Sprite_DrawBlendedRotated, target, picture,
                 *(uint32_t *)&self->x,
                 *(uint32_t *)&self->y,
                 (uint32_t)adjusted,
                 *(uint32_t *)(fr + 0x10),
                 *(uint32_t *)(fr + 0x10),
                 (uint32_t)div_pow2(blend, 1));

            object = (uint32_t)self->pictures.list.ref.obj;
            vtbl = *(uint32_t *)(uintptr_t)object;
            *(uint32_t *)(fr + 0x18) = 0;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)object,
                      (void *)(fr + 0x18));

            index = *(uint32_t *)(fr + 0x18);
            layout_vtbl = *(uint32_t *)&self->pictures;
            CALL_THIS(*(uint32_t *)(uintptr_t)(layout_vtbl + 8),
                      &self->pictures.list, index, 0xffffffffu);

            scale = *(uint32_t *)(fr + 0x10);
            flags_base = FIELD(uint32_t, &self->pictures.list, 0x28);
            *(uint32_t *)(uintptr_t)(flags_base + index * 4u) = 0;

            images = *(uint32_t *)&self->pictures.list.images.first;
            picture = *(uint32_t *)(uintptr_t)(images + index * 8u + 4u);

            CALL(Sprite_DrawBlendedRotated, target, picture,
                 *(uint32_t *)&self->x,
                 *(uint32_t *)&self->y,
                 (uint32_t)angle, scale, scale, (uint32_t)blend);
        }
    }

    {
        uint32_t ring_blend;

        if (elapsed < 0) {
            uint32_t time = *(uint32_t *)&self->time;
            int32_t cos = cosine((uint32_t)elapsed);
            int32_t term = sar32((int32_t)((uint32_t)cos << 2), 16);

            *(uint32_t *)(fr + 0x10) = time << 9;
            *(uint32_t *)&self->angle += (uint32_t)term;
            ring_blend = (uint32_t)sar32((int32_t)((uint32_t)cos << 7), 16);
        } else if (elapsed == 0) {
            *(uint32_t *)(fr + 0x10) = 0x10000u;
            *(uint32_t *)&self->angle += 4u;
            ring_blend = 0x80u;
        } else {
            int32_t half = div_pow2(elapsed, 1);
            int32_t term = sar32((int32_t)((uint32_t)cosine((uint32_t)(half - 0x80)) << 2), 16);
            int32_t cos;

            *(uint32_t *)&self->angle += (uint32_t)term + 4u;
            if (elapsed < 0x80) {
                *(uint32_t *)(fr + 0x10) = 0x10000u;
            } else {
                *(uint32_t *)(fr + 0x10) = (uint32_t)elapsed << 9;
            }

            cos = cosine((uint32_t)half);
            ring_blend = (uint32_t)sar32((int32_t)((uint32_t)cos * 0xb0u), 16);
        }

        {
            uint32_t object;
            uint32_t vtbl;
            uint32_t index;
            uint32_t layout_vtbl;
            uint32_t flags_base;
            uint32_t scale;
            uint32_t y;
            uint32_t x;
            uint32_t images;
            uint32_t picture;
            uint32_t spin;

            *(uint32_t *)(fr + 0x18) = 1;
            object = (uint32_t)self->pictures.list.ref.obj;
            vtbl = *(uint32_t *)(uintptr_t)object;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)object,
                      (void *)(fr + 0x18));

            index = *(uint32_t *)(fr + 0x18);
            layout_vtbl = *(uint32_t *)&self->pictures;
            CALL_THIS(*(uint32_t *)(uintptr_t)(layout_vtbl + 8),
                      &self->pictures.list, index, 0xffffffffu);

            flags_base = FIELD(uint32_t, &self->pictures.list, 0x28);
            scale = *(uint32_t *)(fr + 0x10);
            *(uint32_t *)(uintptr_t)(flags_base + index * 4u) = 0;

            y = *(uint32_t *)&self->y;
            x = *(uint32_t *)&self->x;
            images = *(uint32_t *)&self->pictures.list.images.first;
            picture = *(uint32_t *)(uintptr_t)(images + index * 8u + 4u);
            spin = *(uint32_t *)&self->angle;

            CALL(Sprite_DrawBlendedRotated, target, picture, x, y,
                 0u - spin, scale, scale, ring_blend);
        }
    }

    if (elapsed > 0) {
        uint32_t object;
        uint32_t vtbl;
        uint32_t index;
        uint32_t layout_vtbl;
        uint32_t flags_base;
        uint32_t images;
        uint32_t picture;
        uint32_t picture_vtbl;
        int32_t blend;
        int32_t *spark;
        uint32_t left;

        object = (uint32_t)self->pictures.list.ref.obj;
        vtbl = *(uint32_t *)(uintptr_t)object;
        *(uint32_t *)(fr + 0x18) = 2;
        CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)object,
                  (void *)(fr + 0x18));

        index = *(uint32_t *)(fr + 0x18);
        layout_vtbl = *(uint32_t *)&self->pictures;
        CALL_THIS(*(uint32_t *)(uintptr_t)(layout_vtbl + 8),
                  &self->pictures.list, index, 0xffffffffu);

        flags_base = FIELD(uint32_t, &self->pictures.list, 0x28);
        *(uint32_t *)(uintptr_t)(flags_base + index * 4u) = 0;

        images = *(uint32_t *)&self->pictures.list.images.first;
        picture = *(uint32_t *)(uintptr_t)(images + index * 8u + 4u);
        picture_vtbl = *(uint32_t *)(uintptr_t)picture;
        CALL_THIS(*(uint32_t *)(uintptr_t)(picture_vtbl + 0x38),
                  (void *)(uintptr_t)picture,
                  (void *)(fr + 0x24), (void *)(fr + 0x20));

        blend = sar32(cosine((uint32_t)(elapsed - 0x80)), 8);
        *(int32_t *)(fr + 0x14) = blend;
        if (blend > 0xff) {
            *(int32_t *)(fr + 0x14) = 0xff;
        }

        spark = &self->ring[0][0];
        *(int32_t *)(fr + 0x10) = elapsed;
        *(uint32_t *)(fr + 0x1c) = 8;
        left = 8;

        while (left != 0) {
            int32_t step = div_pow2(elapsed, 3);

            if (elapsed >= 0) {
                uint32_t object2;
                uint32_t vtbl2;
                uint32_t index2;
                uint32_t layout_vtbl2;
                uint32_t flags_base2;
                uint32_t blend_now;
                int32_t square;
                int32_t drop;
                int32_t y;
                int32_t x;
                uint32_t images2;
                uint32_t spark_picture;
                uint32_t target_vtbl;

                *(uint32_t *)(fr + 0x18) = (uint32_t)((step & 1) + 2);

                object2 = (uint32_t)self->pictures.list.ref.obj;
                vtbl2 = *(uint32_t *)(uintptr_t)object2;
                CALL_THIS(*(uint32_t *)(uintptr_t)vtbl2, (void *)(uintptr_t)object2,
                          (void *)(fr + 0x18));

                index2 = *(uint32_t *)(fr + 0x18);
                layout_vtbl2 = *(uint32_t *)&self->pictures;
                CALL_THIS(*(uint32_t *)(uintptr_t)(layout_vtbl2 + 8),
                          &self->pictures.list, index2, 0xffffffffu);

                flags_base2 = FIELD(uint32_t, &self->pictures.list, 0x28);
                *(uint32_t *)(uintptr_t)(flags_base2 + index2 * 4u) = 0;

                blend_now = *(uint32_t *)(fr + 0x14);
                square = (int32_t)((uint32_t)step * (uint32_t)step);
                drop = div_pow2(square, 4);

                y = spark[1] - drop - div_pow2(*(int32_t *)(fr + 0x20), 1);
                x = spark[0] - div_pow2(*(int32_t *)(fr + 0x24), 1);

                images2 = *(uint32_t *)&self->pictures.list.images.first;
                spark_picture = *(uint32_t *)(uintptr_t)(images2 + index2 * 8u + 4u);
                target_vtbl = *(uint32_t *)target;

                CALL_THIS(*(uint32_t *)(uintptr_t)(target_vtbl + 0xb0),
                          target,
                          spark_picture, (uint32_t)x, (uint32_t)y,
                          blend_now, 0, 0, 0);
            }

            elapsed = *(int32_t *)(fr + 0x10) - 0x10;
            spark += 2;
            left = *(uint32_t *)(fr + 0x1c) - 1u;
            *(int32_t *)(fr + 0x10) = elapsed;
            *(uint32_t *)(fr + 0x1c) = left;
        }
    }
}
