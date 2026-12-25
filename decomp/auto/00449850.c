#include "../decomp.h"

/* the address of a virtual function, off bytes into the object's vtable */
static uint32_t GetVfn(uint8_t *obj, uint32_t off)
{
    uint32_t vt = *(uint32_t *)obj;
    return *(uint32_t *)(uintptr_t)(vt + off);
}

/* updates a collection of timed slots, redraws their sprites, and advances their state */
GAME_FN(0x449850, THISCALL, uint32_t, FieldView_Draw, (uint8_t *self, uint8_t *target))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t time = FIELD(uint32_t, self, 0x10);

    if (time == 0u) {
        /* the fade has not started: show the terrain's ground picture */
        uint32_t index;
        uint8_t *pool;
        uint8_t *pictures;
        uint8_t *slots;
        uint32_t draw_fn;
        uint32_t sprite;

        FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x18) * 2u + 2u;
        pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        CALL_THIS(GetVfn(pool, 0), pool, frame + 0x10);

        index = FIELD(uint32_t, frame, 0x10);
        pictures = self + 0x28;
        CALL_THIS(GetVfn(pictures, 8), pictures, index, 0xffffffffu);

        slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
        FIELD(uint32_t, slots, index * 4u) = 0u;

        draw_fn = GetVfn(target, 0xc);
        slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
        sprite = FIELD(uint32_t, slots, index * 8u + 4u);
        CALL_THIS(draw_fn, target, sprite, 0xe6u, 0u, 0u, 0u, 0u);
    } else if ((int32_t)time >= 0x180) {
        /* the fade is over: switch to the next terrain for good */
        uint8_t *pictures = self + 0x28;
        uint8_t *current = self + 0x15c;
        uint8_t *pool;
        uint8_t *slots;
        uint32_t terrain_index;
        uint32_t next_terrain;
        uint32_t index;
        uint32_t draw_fn;
        uint32_t sprite;

        terrain_index = FIELD(uint32_t, self, 0x18) * 2u + 2u;
        CALL_THIS(GetVfn(pictures, 0xc), pictures, terrain_index);
        CALL_THIS(GetVfn(current, 4), current);

        FIELD(uint32_t, self, 0x10) = 0u;
        next_terrain = FIELD(uint32_t, self, 0x1c);
        FIELD(uint32_t, self, 0x18) = next_terrain;

        FIELD(uint32_t, frame, 0x10) = next_terrain * 2u + 2u;
        pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        CALL_THIS(GetVfn(pool, 0), pool, frame + 0x10);

        index = FIELD(uint32_t, frame, 0x10);
        CALL_THIS(GetVfn(pictures, 8), pictures, index, 0xffffffffu);

        slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
        FIELD(uint32_t, slots, index * 4u) = 0u;

        draw_fn = GetVfn(target, 0xc);
        slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
        sprite = FIELD(uint32_t, slots, index * 8u + 4u);
        CALL_THIS(draw_fn, target, sprite, 0xe6u, 0u, 0u, 0u, 0u);
    } else {
        uint8_t *pictures = self + 0x28;

        /* while the fade runs, copy the next terrain's picture into current once */
        if (FIELD(uint32_t, self, 0x160) == 0u) {
            uint32_t index;
            uint8_t *pool;
            uint8_t *slots;
            uint32_t sprite;
            uint32_t copy_addr;
            uint8_t *copy;
            uint8_t *current;

            FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x18) * 2u + 2u;
            pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            CALL_THIS(GetVfn(pool, 0), pool, frame + 0x10);

            index = FIELD(uint32_t, frame, 0x10);
            CALL_THIS(GetVfn(pictures, 8), pictures, index, 0xffffffffu);

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
            FIELD(uint32_t, slots, index * 4u) = 0u;

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
            sprite = FIELD(uint32_t, slots, index * 8u + 4u);
            copy_addr = CALL(Surface_CopyShared, sprite, frame + 0x1c);
            copy = (uint8_t *)(uintptr_t)copy_addr;
            current = self + 0x15c;

            if (current != copy) {
                uint32_t prev;
                uint32_t prev_addr;
                uint8_t *prev_node;

                CALL_THIS(GetVfn(current, 4), current);

                if (FIELD(uint32_t, copy, 8) != 0u) {
                    FIELD(uint32_t, current, 8) = copy_addr;
                    prev = FIELD(uint32_t, copy, 0xc);
                    FIELD(uint32_t, current, 0xc) = prev;
                    prev_addr = FIELD(uint32_t, copy, 0xc);
                    prev_node = (uint8_t *)(uintptr_t)prev_addr;
                    FIELD(uint32_t, prev_node, 8) = (uint32_t)(uintptr_t)current;
                    FIELD(uint32_t, copy, 0xc) = (uint32_t)(uintptr_t)current;
                }

                FIELD(uint32_t, current, 4) = FIELD(uint32_t, copy, 4);
            }

            FIELD(uint32_t, frame, 0x1c) = ADDR(LayerRef_Vtable);
            CALL(SharedRef_Release, frame + 0x1c);
        }

        {
            uint32_t index;
            uint8_t *pool;
            uint8_t *slots;
            uint32_t sprite;
            uint32_t fade;
            int32_t progress;
            int32_t step;
            int32_t prev_step;
            uint64_t end_pos;
            uint64_t start_pos;
            uint32_t line_surface;
            uint32_t draw_fn;

            FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x1c) * 2u + 2u;
            pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            CALL_THIS(GetVfn(pool, 0), pool, frame + 0x10);

            index = FIELD(uint32_t, frame, 0x10);
            CALL_THIS(GetVfn(pictures, 8), pictures, index, 0xffffffffu);

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
            FIELD(uint32_t, slots, index * 4u) = 0u;

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
            sprite = FIELD(uint32_t, slots, index * 8u + 4u);

            fade = FIELD(uint32_t, self, 0x10);
            progress = (int32_t)(fade * 0x24u);
            step = progress / 0x180;

            end_pos = CALL64(FieldView_GetMarkPos, (uint32_t)step);
            prev_step = (int32_t)((uint32_t)step - 1u);
            FIELD(uint32_t, frame, 0x1c) = (uint32_t)end_pos;
            FIELD(uint32_t, frame, 0x20) = (uint32_t)(end_pos >> 32);

            start_pos = CALL64(FieldView_GetMarkPos, (uint32_t)prev_step);
            FIELD(uint32_t, frame, 0x14) = (uint32_t)(start_pos >> 32);
            FIELD(uint32_t, frame, 0x10) = (uint32_t)start_pos;

            CALL(Surface_DrawThickLine, FIELD(uint32_t, self, 0x160), sprite, frame + 0x10, frame + 0x1c, 0x40);

            line_surface = FIELD(uint32_t, self, 0x160);
            draw_fn = GetVfn(target, 0xc);
            CALL_THIS(draw_fn, target, line_surface, 0xe6u, 0u, 0u, 0u, 0u);
        }
    }

    /* the ten zones: grow each zone's blocked counter by one step and draw its mark */
    FIELD(uint32_t, frame, 0x10) = 0u;
    FIELD(uint32_t, frame, 0x18) = 0u;

    for (;;) {
        uint32_t bit_shift = FIELD(uint32_t, frame, 0x18);
        uint32_t zone_index = FIELD(uint32_t, frame, 0x10);
        uint32_t flags = (FIELD(uint32_t, self, 0x24) >> (bit_shift & 31u)) & 7u;

        if (flags != 0u) {
            int32_t place = (int32_t)zone_index;
            int32_t player = place / 5;
            int32_t zone = place % 5;
            uint64_t pos;
            uint8_t *ground_pool;
            uint32_t index;
            uint8_t *ground;
            uint8_t *slots;
            uint32_t draw_fn;
            uint32_t sprite;
            uint32_t x;
            uint32_t y;
            uint32_t blocked;
            uint32_t shift;
            uint32_t mask;
            uint32_t grow;

            pos = CALL64(Place_GetFirstCardPos, (uint32_t)player, zone);
            FIELD(uint32_t, frame, 0x1c) = (uint32_t)pos;
            FIELD(uint32_t, frame, 0x20) = (uint32_t)(pos >> 32);

            FIELD(uint32_t, frame, 0x3c) = flags / 2u;
            ground_pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x104);
            CALL_THIS(GetVfn(ground_pool, 0), ground_pool, frame + 0x3c);

            index = FIELD(uint32_t, frame, 0x3c);
            ground = self + 0xb4;
            CALL_THIS(GetVfn(ground, 8), ground, index, 0xffffffffu);

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xdc);
            FIELD(uint32_t, slots, index * 4u) = 0u;

            draw_fn = GetVfn(target, 0x50);
            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x114);
            sprite = FIELD(uint32_t, slots, index * 8u + 4u);
            x = FIELD(uint32_t, frame, 0x1c);
            y = FIELD(uint32_t, frame, 0x20);

            CALL_THIS(draw_fn, target, sprite, x, y, 0u, 0x100u);

            blocked = FIELD(uint32_t, self, 0x24);
            shift = FIELD(uint32_t, frame, 0x18);
            mask = 7u << (shift & 31u);
            grow = (flags < 7u) ? 1u : 0u;
            FIELD(uint32_t, self, 0x24) =
                ((flags + grow) << (shift & 31u)) | (blocked & ~mask);
        }

        {
            uint32_t next_shift = FIELD(uint32_t, frame, 0x18) + 3u;
            uint32_t next_zone = FIELD(uint32_t, frame, 0x10) + 1u;
            FIELD(uint32_t, frame, 0x10) = next_zone;
            FIELD(uint32_t, frame, 0x18) = next_shift;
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
            uint32_t zone = FIELD(uint8_t, self, 0x21);
            uint64_t pos;
            int32_t frame_count;
            uint32_t angle;
            uint8_t *ground_pool;
            uint32_t index;
            uint8_t *ground;
            uint8_t *slots;
            uint32_t x;
            uint32_t y;
            uint32_t sprite;
            uint32_t result;

            pos = CALL64(Place_GetFirstCardPos, side, zone);
            FIELD(uint32_t, frame, 0x14) = (uint32_t)(pos >> 32);
            FIELD(uint32_t, frame, 0x10) = (uint32_t)pos;

            frame_count = GAME_VAR(int32_t, ADDR(Game_FrameCount));
            angle = (0u - (uint32_t)frame_count) << 2;

            FIELD(uint32_t, frame, 0x3c) = 5u;
            ground_pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x104);
            CALL_THIS(GetVfn(ground_pool, 0), ground_pool, frame + 0x3c);

            index = FIELD(uint32_t, frame, 0x3c);
            ground = self + 0xb4;
            CALL_THIS(GetVfn(ground, 8), ground, index, 0xffffffffu);

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xdc);
            FIELD(uint32_t, slots, index * 4u) = 0u;

            x = FIELD(uint32_t, frame, 0x10);
            y = FIELD(uint32_t, frame, 0x14);
            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x114);
            sprite = FIELD(uint32_t, slots, index * 8u + 4u);

            CALL(Sprite_DrawRotScaled, target, sprite, x, y, angle, 0x10000u, 0x10000u, 0u);

            ground_pool = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x104);
            FIELD(uint32_t, frame, 0x18) = 4u;
            CALL_THIS(GetVfn(ground_pool, 0), ground_pool, frame + 0x18);

            index = FIELD(uint32_t, frame, 0x18);
            CALL_THIS(GetVfn(ground, 8), ground, index, 0xffffffffu);

            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xdc);
            FIELD(uint32_t, slots, index * 4u) = 0u;

            x = FIELD(uint32_t, frame, 0x10);
            y = FIELD(uint32_t, frame, 0x14);
            slots = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x114);
            sprite = FIELD(uint32_t, slots, index * 8u + 4u);

            result = CALL(Sprite_DrawRotScaled, target, sprite, x, y,
                                angle + angle, 0x10000u, 0x10000u, 0u);

            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return result;
        }
    }
}
