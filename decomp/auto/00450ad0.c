#include "../decomp.h"

static int32_t Lookup_Cosine(uint32_t index)
{
    return FIELD(int32_t, (uint8_t *)ADDR(Math_Cosines), index * 4);
}

/* draws the card being shown, with its size and fade following the effect's time */
GAME_FN(0x450ad0, THISCALL, uint32_t, ShowCardEffect_Draw, (uint8_t *self, uint8_t *arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t time = FIELD(int32_t, self, 0x10);
    int32_t scale;
    int32_t height;

    if (time < 0) {
        scale = Lookup_Cosine((uint32_t)time & 0x1ff) >> 9;
    } else {
        scale = 0x80;
    }
    if (time < 0x100) {
        height = (int32_t)((uint32_t)scale + (uint32_t)scale);
    } else {
        height = Lookup_Cosine(((uint32_t)time - 0x100) & 0x1ff) >> 8;
    }

    uint8_t *pictures = (uint8_t *)(uintptr_t)(uint32_t)CardArt_FullList;

    FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x12c);
    {
        uint8_t *shared = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x50);
        uint8_t *vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, shared, 0x00);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x00), shared, (uint32_t)(uintptr_t)(frame + 0x10));
    }
    uint32_t id = FIELD(uint32_t, frame, 0x10);
    {
        uint8_t *vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x00);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x08), pictures, id, 0xffffffffu);
    }
    {
        uint8_t *marks = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x28);
        FIELD(uint32_t, marks, id * 4) = 0;
    }
    {
        uint8_t *images = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60);
        uint8_t *image = (uint8_t *)(uintptr_t)FIELD(uint32_t, images, id * 8 + 4);
        uint8_t *vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, image, 0x00);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x38), image,
                  (uint32_t)(uintptr_t)(frame + 0x14),
                  (uint32_t)(uintptr_t)(frame + 0x18));
    }

    int32_t size_x = FIELD(int32_t, frame, 0x14);
    int32_t size_y = FIELD(int32_t, frame, 0x18);
    int32_t scaled_x = (int32_t)((uint32_t)size_x * (uint32_t)scale) >> 8;
    int32_t scaled_y = (int32_t)((uint32_t)size_y * (uint32_t)scale) >> 8;
    FIELD(int32_t, frame, 0x1c) = scaled_x;
    FIELD(int32_t, frame, 0x20) = scaled_y;

    pictures = (uint8_t *)(uintptr_t)(uint32_t)CardArt_FullList;
    FIELD(uint32_t, frame, 0x10) = FIELD(uint32_t, self, 0x12c);
    {
        uint8_t *shared = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x50);
        uint8_t *vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, shared, 0x00);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x00), shared, (uint32_t)(uintptr_t)(frame + 0x10));
    }
    id = FIELD(uint32_t, frame, 0x10);
    {
        uint8_t *vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x00);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x08), pictures, id, 0xffffffffu);
    }
    {
        uint8_t *marks = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x28);
        FIELD(uint32_t, marks, id * 4) = 0;
    }

    int32_t draw_width = FIELD(int32_t, frame, 0x1c);
    int32_t draw_height = FIELD(int32_t, frame, 0x20);
    int32_t x = (int32_t)((uint32_t)FIELD(int32_t, self, 0x14) - (uint32_t)(draw_width / 2));
    int32_t y = (int32_t)((uint32_t)FIELD(int32_t, self, 0x18) - (uint32_t)(draw_height / 2));
    uint8_t *arg_vtbl = (uint8_t *)(uintptr_t)FIELD(uint32_t, arg, 0x00);
    {
        uint8_t *images = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60);
        uint8_t *image = (uint8_t *)(uintptr_t)FIELD(uint32_t, images, id * 8 + 4);
        FIELD(uint32_t, frame, 0x28) = (uint32_t)(uintptr_t)arg_vtbl;
        CALL_THIS(FIELD(uint32_t, arg_vtbl, 0x48), arg,
                  (uint32_t)(uintptr_t)image,
                  (uint32_t)x, (uint32_t)y, (uint32_t)height, 0,
                  (uint32_t)(uintptr_t)(frame + 0x1c), 0);
    }

    time = FIELD(int32_t, self, 0x10);
    if (time >= 0 && time <= 0x100) {
        return CALL(ActivateEffect_Draw, self, (uint32_t)(uintptr_t)arg);
    }
    return (uint32_t)time;
}
