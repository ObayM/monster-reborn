#include "../types/place_marks.h"

/* splits the 64-bit screen position of a spot into its two halves */
static void GetSpotScreenPos(uint32_t player, uint32_t place, uint32_t index, uint32_t *lo, uint32_t *hi) {
    uint64_t pos = CALL64(Place_GetScreenPos, player, place, index);
    *lo = (uint32_t)pos;
    *hi = (uint32_t)(pos >> 32);
}

/* constructs an effect object, initialising its sub-objects and random offsets */
GAME_FN(0x486d80, THISCALL, uint32_t, TributeMark_Construct, (TributeMark *self, uint16_t *spot, uint32_t released)) {
    String file;
    String prefix;
    uint32_t full_path[4];
    uint32_t prefix_alloc;
    Layout *layout;

    CALL(ScreenObject_Construct, self, 1);

    self->object.vtbl = ADDR(PlaceMark_BaseVtable);
    self->released = (uint8_t)released;
    self->time = 0;
    self->angle = 0;

    layout = &self->pictures;

    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    CALL(Vector_ConstructWithAlloc, &layout->name, (uint8_t *)&released);

    layout->list.vtbl = ADDR(Layout_Vtable);
    self->object.vtbl = ADDR(TributeMark_Vtable);
    self->object.layer = 0x110;

    {
        uint16_t packed = *spot;
        uint32_t x, y;
        GetSpotScreenPos((uint32_t)(packed & 1), (uint32_t)((packed >> 1) & 0x1f), (uint32_t)((packed >> 6) & 0xff), &x, &y);
        self->x = x;
        self->y = y;
    }

    self->spot = *spot;

    {
        uint32_t file_string = CALL(String_Construct, (uint8_t *)&file, STR(0x5ec7a0, "duel/effect/sacrifice.txt"), (uint8_t *)&spot);
        uint32_t prefix_string;

        /* the empty allocator's byte, whatever the caller left on its stack */
        ((uint8_t *)&prefix_alloc)[0] = ORIG_STACK(uint8_t, 0x13);
        ((uint8_t *)&prefix_alloc)[1] = ORIG_STACK(uint8_t, 0x14);
        ((uint8_t *)&prefix_alloc)[2] = ORIG_STACK(uint8_t, 0x15);
        ((uint8_t *)&prefix_alloc)[3] = ORIG_STACK(uint8_t, 0x16);

        prefix_string = CALL(String_Construct, (uint8_t *)&prefix, STR(0x5eb5e0, "Mege/y/"), (uint8_t *)&prefix_alloc);

        CALL(String_Concat, full_path, prefix_string, file_string);

        {
            uint32_t vtable = layout->list.vtbl;
            uint32_t load = *(uint32_t *)vtable;
            CALL_THIS(load, layout, full_path[0], full_path[1], full_path[2], full_path[3]);
        }
    }

    CALL(String_Tidy, (uint8_t *)&prefix, 1);
    CALL(String_Tidy, (uint8_t *)&file, 1);

    /* the eight ring points sit at fixed angles round the card, with a random radius */
    {
        int32_t angle = 0;
        uint32_t ring_offset = 0xb4;
        do {
            uint32_t random_value = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister));
            uint32_t scale = (random_value & 0x1f) + 0x10;
            /* angle / 8, rounding towards zero */
            int32_t rounding = (angle >> 31) & 7;
            int32_t index = (angle + rounding) >> 3;
            uint32_t cosine_index = (uint32_t)index & 0x1ff;
            uint32_t sine_index = (uint32_t)(index - 0x80) & 0x1ff;

            int32_t cosine = GAME_VAR(int32_t, ADDR(Math_Cosines) + cosine_index * 4);
            int32_t x_offset = (int32_t)((uint32_t)cosine * scale) >> 16;
            FIELD(uint32_t, self, ring_offset) = (uint32_t)x_offset + self->x;

            int32_t sine = GAME_VAR(int32_t, ADDR(Math_Cosines) + sine_index * 4);
            int32_t y_offset = (int32_t)((uint32_t)sine * scale) >> 16;
            FIELD(uint32_t, self, ring_offset + 4) = (uint32_t)y_offset + self->y;

            angle += 0x200;
            ring_offset += 8;
        } while (angle < 0x1000);
    }

    return (uint32_t)self;
}
