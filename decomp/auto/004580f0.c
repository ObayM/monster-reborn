#include "../decomp.h"

/* Splits the two halves of the screen position returned by the guest call. */
static void Call45c140_Ret64(uint32_t player, uint32_t place, uint32_t position, uint32_t *lo, uint32_t *hi)
{
    unsigned long long r =
        CALL64(Place_GetScreenPos, player, place, position);
    *lo = (uint32_t)r;
    *hi = (uint32_t)(r >> 32);
}

/* One letter of the Destiny Board appearing. */
GAME_FN(0x4580f0, THISCALL, uint32_t *, BoardEffect_Construct,
        (uint32_t *self, int32_t letter_index, uint16_t *place_code, uint32_t variant))
{
    uint8_t *self_bytes = (uint8_t *)self;
    uint8_t *layout_bytes;
    uint8_t *surface_bytes;
    uint32_t file_name_result;
    uint32_t folder_result;
    uint32_t file_name[4];
    uint32_t folder[4];
    uint32_t path[4];
    int32_t width;
    int32_t height;
    uint32_t image_index;
    uint8_t letter;

    CALL(ScreenObject_Construct, self, 1);

    layout_bytes = self_bytes + 0x24;
    CALL(ImageList_ConstructBase, layout_bytes);
    CALL(Vector_Construct, layout_bytes + 0x5c);

    FIELD(uint32_t, layout_bytes, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, layout_bytes, 0x6c) = 0;
    FIELD(uint32_t, layout_bytes, 0x78) = 0;
    FIELD(uint32_t, layout_bytes, 0x74) = 0;
    FIELD(uint32_t, layout_bytes, 0x70) = 0;

    CALL(Vector_ConstructWithAlloc, layout_bytes + 0x7c, &ORIG_STACK(uint8_t, 0x12));
    FIELD(uint32_t, layout_bytes, 0x00) = ADDR(Layout_Vtable);

    surface_bytes = self_bytes + 0xb0;
    CALL(Surface_Construct, surface_bytes);

    FIELD(uint32_t, self, 0x00) = ADDR(BoardEffect_Vtable);

    {
        uint16_t packed = *place_code;
        uint32_t player = (uint32_t)(packed & 1);
        uint32_t place = (uint32_t)((packed >> 1) & 0x1f);
        uint32_t position = (uint32_t)((packed >> 6) & 0xff);
        Call45c140_Ret64(player, place, position,
                         (uint32_t *)(self_bytes + 0x1c),
                         (uint32_t *)(self_bytes + 0x20));
    }

    file_name_result = CALL(String_Construct, file_name, (const char *)STR(0x5ebe2c, "duel/effect/vija.txt"), &ORIG_STACK(uint8_t, 0x12));
    folder_result = CALL(String_Construct, folder, (const char *)STR(0x5eb5e0, "Mege/y/"), &ORIG_STACK(uint8_t, 0x13));

    CALL(String_Concat, path, folder_result, file_name_result);

    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, layout_bytes, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x00), layout_bytes, path[0], path[1], path[2], path[3]);
    }

    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file_name, 1);

    {
        int32_t remainder = letter_index % 5;
        letter = (uint8_t)variant;

        FIELD(uint8_t, self, 0x18) = letter;
        FIELD(int32_t, self, 0x14) = remainder;

        if (letter == 0) {
            FIELD(int32_t, self, 0x10) = -4;
        } else {
            FIELD(int32_t, self, 0x10) = -4 - remainder * 0x48;
        }

        FIELD(uint32_t, self, 0x08) = 3;

        {
            uint16_t packed = *place_code;
            if ((packed & 0x3e) == 0x16) {
                FIELD(uint32_t, self, 0x0c) = (((packed >> 6) & 0xff) << 4) + 0x201;
            } else {
                FIELD(uint32_t, self, 0x0c) = 0x120;
            }
        }
    }

    image_index = 3;

    {
        uint8_t *obj = (uint8_t *)FIELD(uint32_t, layout_bytes, 0x50);
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, obj, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x00), obj, &image_index);
    }

    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, layout_bytes, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), layout_bytes, image_index, 0xffffffffu);
    }

    {
        uint8_t *priorities = (uint8_t *)FIELD(uint32_t, layout_bytes, 0x28);
        FIELD(uint32_t, priorities, image_index * 4u) = 0;
    }

    {
        uint8_t *images = (uint8_t *)FIELD(uint32_t, layout_bytes, 0x60);
        uint8_t *image = (uint8_t *)FIELD(uint32_t, images, image_index * 8u + 4u);
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, image, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), image, &width, &height);
    }

    {
        uint8_t *scale = (uint8_t *)FIELD(uint32_t, self, 0x2c);
        int32_t raw = FIELD(int32_t, scale, 0x1c);
        int32_t divisor = raw / 1000;
        int32_t scaled_width = width / divisor;

        width = scaled_width;

        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, surface_bytes, 0x00);
            CALL_THIS(FIELD(uint32_t, vt, 0x68), surface_bytes, (uint32_t)scaled_width, (uint32_t)height, 1);
        }
    }

    FIELD(uint8_t, self, 0x12a) = 1;

    CALL(Sound_Play, 0x10000022u + (letter != 0 ? 1u : 0u), 0);

    return self;
}
