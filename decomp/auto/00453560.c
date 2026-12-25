#include "../decomp.h"

typedef struct ShuffleEffectScratch {
    uint8_t padding_00[0x10];
    uint32_t selection;         /* 0x10 */
    uint32_t screen_y;          /* 0x14 */
    uint32_t height;            /* 0x18 */
    uint32_t width;             /* 0x1c */
    uint32_t second_width;      /* 0x20 */
    union {
        uint32_t object;
        uint32_t factor;
    } second;                   /* 0x24 */
    uint32_t scale;             /* 0x28 */
    uint32_t second_height;     /* 0x2c */
    uint32_t draw_width;        /* 0x30 */
    uint32_t draw_height;       /* 0x34 */
} ShuffleEffectScratch;

static int32_t ShuffleEffect_Half(int32_t value)
{
    return value / 2;
}

static int32_t ShuffleEffect_Div256(int32_t value)
{
    return value / 256;
}

static uint32_t ShuffleEffect_ClearSelection(uint8_t *self, ShuffleEffectScratch *scratch)
{
    uint32_t object = FIELD(uint32_t, self, 0x68);
    uint32_t vtable = FIELD(uint32_t, (void *)object, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtable, 0);
    uint32_t index;
    uint32_t base;

    CALL_THIS(fn, (void *)object, &scratch->selection);

    index = scratch->selection;
    vtable = FIELD(uint32_t, self + 0x18, 0);
    fn = FIELD(uint32_t, (void *)vtable, 0x08);
    CALL_THIS(fn, self + 0x18, index, 0xffffffff);

    base = FIELD(uint32_t, self, 0x40);
    index = scratch->selection;
    FIELD(uint32_t, (void *)base, index * 4) = 0;
    return index;
}

static uint32_t ShuffleEffect_ObjectAt(uint8_t *self, uint32_t index)
{
    uint32_t base = FIELD(uint32_t, self, 0x78);

    return FIELD(uint32_t, (void *)base, index * 8 + 4);
}

static void ShuffleEffect_GetSize(uint32_t object, uint32_t *width, uint32_t *height)
{
    uint32_t vtable = FIELD(uint32_t, (void *)object, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtable, 0x38);

    CALL_THIS(fn, (void *)object, width, height);
}

static uint32_t ShuffleEffect_DrawObject(uint8_t *target, uint32_t object, uint32_t x, uint32_t y)
{
    uint32_t vtable = FIELD(uint32_t, target, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtable, 0x4c);

    return CALL_THIS(fn, target, (void *)object, x, y, 0, 0, 0);
}

static uint32_t ShuffleEffect_DrawScaled(uint8_t *target, uint32_t object, uint32_t x, uint32_t y,
                                         uint32_t scale, uint32_t *size)
{
    uint32_t vtable = FIELD(uint32_t, target, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtable, 0x48);

    return CALL_THIS(fn, target, (void *)object, x, y, scale, 0, size, 0);
}

/* Draws the selected shuffle objects according to the effect state. */
GAME_FN(0x453560, THISCALL, uint32_t, ShuffleEffect_Draw, (uint8_t *self, uint8_t *argObj))
{
    ShuffleEffectScratch *scratch = (ShuffleEffectScratch *)guest_frame();
    uint32_t center_x = GAME_VAR(uint32_t, 0x5db570);
    uint32_t index;
    uint32_t object;
    int32_t state;

    scratch->selection = 0;
    scratch->draw_width = center_x;

    index = ShuffleEffect_ClearSelection(self, scratch);
    object = ShuffleEffect_ObjectAt(self, index);
    ShuffleEffect_GetSize(object, &scratch->width, &scratch->height);

    state = FIELD(int32_t, self, 0x14);
    scratch->selection = (uint32_t)((state / 8) % 5 + 1);

    index = ShuffleEffect_ClearSelection(self, scratch);
    object = ShuffleEffect_ObjectAt(self, index);
    scratch->second.object = object;
    ShuffleEffect_GetSize(object, &scratch->second_width, &scratch->second_height);

    state = FIELD(int32_t, self, 0x14);
    if (state >= 0x40 && state <= 0x100) {
        if ((state & 0x3f) == 0) {
            CALL(Sound_Play, 0x1000000f, 0);
        }

        scratch->selection = 0;
        ShuffleEffect_ClearSelection(self, scratch);

        {
            int32_t width = (int32_t)scratch->width;
            int32_t height = (int32_t)scratch->height;
            uint32_t x = center_x - (uint32_t)ShuffleEffect_Half(width);
            uint32_t y = 300 - (uint32_t)ShuffleEffect_Half(height);
            uint32_t base = FIELD(uint32_t, self, 0x78);
            uint32_t selected = scratch->selection;
            uint32_t draw_object = FIELD(uint32_t, (void *)base, selected * 8 + 4);

            ShuffleEffect_DrawObject(argObj, draw_object, x, y);
        }

        {
            int32_t second_width = (int32_t)scratch->second_width;
            int32_t height = (int32_t)scratch->height;
            uint32_t x = center_x - (uint32_t)ShuffleEffect_Half(second_width);
            uint32_t y = 326 - (uint32_t)ShuffleEffect_Half(height);
            uint32_t draw_object = scratch->second.object;

            return ShuffleEffect_DrawObject(argObj, draw_object, x, y);
        }
    } else {
        uint64_t screen_pos = CALL64(Place_GetScreenPos, FIELD(uint32_t, self, 0x10), 0xd, 0);
        int32_t current_state = FIELD(int32_t, self, 0x14);
        uint32_t screen_x = (uint32_t)screen_pos;
        uint32_t screen_y = (uint32_t)(screen_pos >> 32);
        uint32_t state_value;
        uint32_t scale;
        int32_t half_scale;
        uint32_t factor;
        uint32_t product;
        int32_t offset_x;
        int32_t offset_y;
        uint32_t base_y;
        int32_t size_scale;
        uint32_t base_x;
        int32_t draw_width;
        int32_t draw_height;
        uint32_t x;
        uint32_t y;
        uint32_t base;
        uint32_t selected;
        uint32_t draw_object;

        scratch->selection = screen_x;
        scratch->screen_y = screen_y;

        state_value = (current_state > 0x100) ? 0x140 - (uint32_t)current_state : (uint32_t)current_state;
        scale = state_value * 4;
        scratch->scale = scale;

        half_scale = ShuffleEffect_Half((int32_t)scale);
        factor = 0x100 - scale;

        product = (screen_x - center_x) * factor;
        scratch->second.factor = factor;
        scratch->selection = 0;

        offset_x = ShuffleEffect_Div256((int32_t)product);
        product = (screen_y - 0x12c) * factor;
        offset_y = ShuffleEffect_Div256((int32_t)product);

        base_y = 0x12c + (uint32_t)offset_y;
        size_scale = half_scale + 0x80;

        product = (uint32_t)size_scale * scratch->width;
        scratch->draw_width = (uint32_t)ShuffleEffect_Div256((int32_t)product);

        product = (uint32_t)size_scale * scratch->height;
        scratch->draw_height = (uint32_t)ShuffleEffect_Div256((int32_t)product);

        base_x = center_x + (uint32_t)offset_x;

        ShuffleEffect_ClearSelection(self, scratch);

        draw_width = (int32_t)scratch->draw_width;
        draw_height = (int32_t)scratch->draw_height;
        x = base_x - (uint32_t)ShuffleEffect_Half(draw_width);
        y = base_y - (uint32_t)ShuffleEffect_Half(draw_height);
        scale = scratch->scale;

        base = FIELD(uint32_t, self, 0x78);
        selected = scratch->selection;
        draw_object = FIELD(uint32_t, (void *)base, selected * 8 + 4);

        return ShuffleEffect_DrawScaled(argObj, draw_object, x, y, scale, &scratch->draw_width);
    }
}
