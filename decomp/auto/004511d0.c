#include "../decomp.h"

static void ReleaseStringText(uint32_t ptr)
{
    if (ptr != 0) {
        uint8_t *base = (uint8_t *)(ptr - 1);
        uint8_t users = *base;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)base);
        } else {
            *base = (uint8_t)(users - 1);
        }
    }
}

static uint64_t Call_Place_GetScreenPos64(uint32_t a, uint32_t b, uint32_t c)
{
    return CALL64(Place_GetScreenPos, a, b, c);
}

/* Builds the explosion effect for a packed descriptor: bit 0 the player, bits 1-5 the place, bits 6-13 the card */
GAME_FN(0x4511d0, THISCALL, uint8_t *, ExplosionEffect_Construct,
        (uint8_t *self, uint32_t unused_arg, uint16_t *descriptor))
{
    uint32_t file_name[4];
    uint32_t prefix[4];
    uint32_t full_name[4];
    uint32_t file_name_result;
    uint32_t prefix_result;
    uint32_t file_text;
    uint8_t *layout;
    uint16_t packed;
    uint64_t screen_pos;
    uint32_t *vtable;

    (void)unused_arg;

    CALL(ScreenObject_Construct, self, 1);

    layout = self + 0x20;
    FIELD(uint32_t, self, 0x10) = 0;

    CALL(AssetList_Construct, layout);
    FIELD(uint32_t, layout, 0x00) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, layout + 0x5c);
    FIELD(uint32_t, layout, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, layout, 0x6c) = 0;
    FIELD(uint32_t, layout, 0x78) = 0;
    FIELD(uint32_t, layout, 0x74) = 0;
    FIELD(uint32_t, layout, 0x70) = 0;
    FIELD(uint8_t, layout, 0x7c) = (uint8_t)(uint32_t)descriptor;

    CALL(String_Tidy, layout + 0x7c, 0);
    FIELD(uint32_t, layout, 0x00) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(ExplosionEffect_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x110;

    packed = *descriptor;
    screen_pos = Call_Place_GetScreenPos64((uint32_t)(packed & 1),
                                           (uint32_t)((packed >> 1) & 0x1f),
                                           (uint32_t)((packed >> 6) & 0xff));

    FIELD(uint32_t, self, 0x14) = (uint32_t)screen_pos;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(screen_pos >> 32);
    FIELD(uint16_t, self, 0x1c) = *descriptor;

    file_name_result = CALL(String_Construct, (uint8_t *)file_name,
                            (const char *)STR(0x5ebd48, "duel/effect/explosion.txt"),
                            (uint8_t *)&descriptor);
    prefix_result = CALL(String_Construct, (uint8_t *)prefix,
                         (const char *)STR(0x5eb5e0, "Mege/y/"),
                         (uint8_t *)&ORIG_STACK(uint8_t, 0x13));

    CALL(String_Concat, (uint32_t)(void *)full_name, prefix_result, file_name_result);

    vtable = (uint32_t *)FIELD(uint32_t, layout, 0x00);
    CALL_THIS(vtable[0], layout, full_name[0], full_name[1], full_name[2], full_name[3]);

    ReleaseStringText(FIELD(uint32_t, (uint8_t *)prefix, 4));
    file_text = FIELD(uint32_t, (uint8_t *)file_name, 4);
    FIELD(uint32_t, (uint8_t *)prefix, 4) = 0;
    FIELD(uint32_t, (uint8_t *)prefix, 8) = 0;
    FIELD(uint32_t, (uint8_t *)prefix, 12) = 0;
    ReleaseStringText(file_text);

    CALL(Sound_Play, 0x10000007, 0);

    return self;
}
