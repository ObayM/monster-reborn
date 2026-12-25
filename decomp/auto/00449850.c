#include "../types/field_view.h"
#include "../pictures.h"
#include "../types/surface.h"

#define FIELD_ALPHA 0xe6u

/* has the list load the picture for the number in the slot, then marks it as just used */
#define LOAD_PICTURE(layout, slot, index) do { \
    void *picker_ = (layout)->list.ref.obj; \
    VCALL(picker_, 0, slot); \
    (index) = *(slot); \
    VCALL(layout, 8, index, 0xffffffffu); \
    ((int32_t *)FIELD(uint32_t, layout, 0x28))[index] = 0; \
} while (0)

#define PICTURE(layout, index) (((OwnedPtr *)(layout)->list.images.first)[index].ptr)

/* draws the field, fading to the next terrain, then the blocked zones and the spinning mark */
GAME_FN(0x449850, THISCALL, uint32_t, FieldView_Draw, (FieldView *self, Surface *target))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t *number = (uint32_t *)(gf + 0x10);
    uint32_t *ground_number = (uint32_t *)(gf + 0x3c);
    int32_t *zone_number = (int32_t *)(gf + 0x10);
    uint32_t *shift = (uint32_t *)(gf + 0x18);
    uint32_t *from = (uint32_t *)(gf + 0x10);       /* the screen places are x, y */
    uint32_t *to = (uint32_t *)(gf + 0x1c);
    SharedRef *copied = (SharedRef *)(gf + 0x1c);
    uint32_t time = self->time;

    if (time == 0u) {
        /* the fade has not started: show the terrain's ground picture */
        uint32_t index;

        *number = self->terrain * 2u + 2u;
        LOAD_PICTURE(&self->pictures, number, index);
        VCALL(target, SURFACE_DRAW, PICTURE(&self->pictures, index), FIELD_ALPHA, 0u, 0u, 0u, 0u);
    } else if ((int32_t)time >= 0x180) {
        /* the fade is over: switch to the next terrain for good */
        SharedRef *current = &self->current;
        uint32_t next_terrain;
        uint32_t index;

        uint32_t old_number = self->terrain * 2u + 2u;
        VCALL(&self->pictures, 0xc, old_number);
        VCALL(current, 4);

        self->time = 0u;
        next_terrain = self->next_terrain;
        self->terrain = next_terrain;

        *number = next_terrain * 2u + 2u;
        LOAD_PICTURE(&self->pictures, number, index);
        VCALL(target, SURFACE_DRAW, PICTURE(&self->pictures, index), FIELD_ALPHA, 0u, 0u, 0u, 0u);
    } else {
        /* while the fade runs, copy the next terrain's picture into current once */
        if (self->current.obj == 0) {
            uint32_t index;

            *number = self->terrain * 2u + 2u;
            LOAD_PICTURE(&self->pictures, number, index);

            uint32_t copy_addr = CALL(Surface_CopyShared, PICTURE(&self->pictures, index), copied);
            SharedRef *copy = (SharedRef *)copy_addr;
            SharedRef *current = &self->current;

            if (current != copy) {
                VCALL(current, 4);

                if (copy->next != 0) {
                    current->next = copy;
                    current->prev = copy->prev;
                    copy->prev->next = current;
                    copy->prev = current;
                }

                current->obj = copy->obj;
            }

            copied->vtbl = ADDR(LayerRef_Vtable);
            CALL(SharedRef_Release, copied);
        }

        {
            uint32_t index;

            *number = self->next_terrain * 2u + 2u;
            LOAD_PICTURE(&self->pictures, number, index);

            uint32_t picture = (uint32_t)PICTURE(&self->pictures, index);
            uint32_t passed = self->time;
            int32_t mark = (int32_t)(passed * 0x24u) / 0x180;

            uint64_t end = CALL64(FieldView_GetMarkPos, (uint32_t)mark);
            int32_t before = (int32_t)((uint32_t)mark - 1u);
            to[0] = (uint32_t)end;
            to[1] = (uint32_t)(end >> 32);

            uint64_t start = CALL64(FieldView_GetMarkPos, (uint32_t)before);
            from[1] = (uint32_t)(start >> 32);
            from[0] = (uint32_t)start;

            CALL(Surface_DrawThickLine, self->current.obj, picture, from, to, 0x40);

            void *lines = self->current.obj;
            VCALL(target, SURFACE_DRAW, lines, FIELD_ALPHA, 0u, 0u, 0u, 0u);
        }
    }

    /* the ten zones: grow each zone's blocked counter by one step and draw its mark */
    *zone_number = 0;
    *shift = 0u;

    for (;;) {
        uint32_t bit = *shift;
        uint32_t zone_index = *zone_number;
        uint32_t flags = (self->blocked >> (bit & 31u)) & 7u;

        if (flags != 0u) {
            int32_t place = (int32_t)zone_index;
            int32_t player = place / 5;
            int32_t zone = place % 5;
            uint32_t index;

            uint64_t pos = CALL64(Place_GetFirstCardPos, (uint32_t)player, zone);
            to[0] = (uint32_t)pos;
            to[1] = (uint32_t)(pos >> 32);

            *ground_number = flags / 2u;
            LOAD_PICTURE(&self->ground_pictures, ground_number, index);

            VCALL(target, SURFACE_DRAW_ALIGNED, PICTURE(&self->ground_pictures, index), to[0], to[1], 0u, 0x100u);

            uint32_t blocked = self->blocked;
            uint32_t at = *shift;
            uint32_t mask = 7u << (at & 31u);
            uint32_t grow = (flags < 7u) ? 1u : 0u;
            self->blocked = ((flags + grow) << (at & 31u)) | (blocked & ~mask);
        }

        {
            uint32_t next_shift = *shift + 3u;
            uint32_t next_zone = *zone_number + 1u;
            *zone_number = next_zone;
            *shift = next_shift;
            if ((int32_t)next_shift >= 0x1e) {
                break;
            }
        }
    }

    /* a marked zone gets two spinning card backs on it */
    {
        uint32_t marked = FIELD(uint32_t, self, 0x20);

        if ((int32_t)marked < 0) {
            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return marked;
        }

        {
            uint32_t side = marked & 0xffu;
            uint32_t zone = self->marked_zone;
            uint32_t index;

            uint64_t pos = CALL64(Place_GetFirstCardPos, side, zone);
            from[1] = (uint32_t)(pos >> 32);
            from[0] = (uint32_t)pos;

            int32_t frame_count = GAME_VAR(int32_t, ADDR(Game_FrameCount));
            uint32_t angle = (0u - (uint32_t)frame_count) << 2;

            *ground_number = 5u;
            LOAD_PICTURE(&self->ground_pictures, ground_number, index);

            uint32_t x = from[0];
            uint32_t y = from[1];
            CALL(Sprite_DrawRotScaled, target, PICTURE(&self->ground_pictures, index), x, y,
                 angle, 0x10000u, 0x10000u, 0u);

            void *picker = self->ground_pictures.list.ref.obj;
            *shift = 4u;
            VCALL(picker, 0, shift);

            index = *shift;
            VCALL(&self->ground_pictures, 8, index, 0xffffffffu);
            ((int32_t *)FIELD(uint32_t, &self->ground_pictures, 0x28))[index] = 0;

            x = from[0];
            y = from[1];
            uint32_t result = CALL(Sprite_DrawRotScaled, target, PICTURE(&self->ground_pictures, index), x, y,
                                   angle + angle, 0x10000u, 0x10000u, 0u);

            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return result;
        }
    }
}
