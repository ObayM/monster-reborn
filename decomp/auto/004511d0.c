#include "../decomp.h"

static void ReleaseStringRef_4511d0(uint32_t ptr)
{
    if (ptr != 0) {
        uint8_t *base = (uint8_t *)(ptr - 1);
        uint8_t c = *base;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)base);
        } else {
            *base = (uint8_t)(c - 1);
        }
    }
}

static uint64_t Call_45c140_64(uint32_t a, uint32_t b, uint32_t c)
{
    return CALL64(Place_GetScreenPos, a, b, c);
}

/* constructs the explosion effect object from a packed 16-bit descriptor */
GAME_FN(0x4511d0, THISCALL, uint8_t *, ExplosionEffect_Construct,
        (uint8_t *self, uint32_t unused_arg, uint16_t *arg2))
{
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t block[4];
    uint32_t ret1;
    uint32_t ret2;
    uint32_t ptr1;
    uint8_t *sub;
    uint16_t w;
    uint64_t r;
    uint32_t *vt;

    (void)unused_arg;

    CALL(ScreenObject_Construct, self, 1);

    sub = self + 0x20;
    FIELD(uint32_t, self, 0x10) = 0;

    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)(uint32_t)arg2;

    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0x00) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(ExplosionEffect_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x110;

    w = *arg2;
    r = Call_45c140_64((uint32_t)(w & 1),
                       (uint32_t)((w >> 1) & 0x1f),
                       (uint32_t)((w >> 6) & 0xff));

    FIELD(uint32_t, self, 0x14) = (uint32_t)r;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(r >> 32);
    FIELD(uint16_t, self, 0x1c) = *arg2;

    ret1 = CALL(String_Construct, (uint8_t *)str1,
                     (const char *)STR(0x5ebd48, "duel/effect/explosion.txt"), (uint8_t *)&arg2);
    ret2 = CALL(String_Construct, (uint8_t *)str2,
                     (const char *)STR(0x5eb5e0, "Mege/y/"),
                     (uint8_t *)&ORIG_STACK(uint8_t, 0x13));

    CALL(String_Concat, (uint32_t)(void *)block, ret2, ret1);

    vt = (uint32_t *)FIELD(uint32_t, sub, 0x00);
    CALL_THIS(vt[0], sub, block[0], block[1], block[2], block[3]);

    ReleaseStringRef_4511d0(FIELD(uint32_t, (uint8_t *)str2, 4));
    ptr1 = FIELD(uint32_t, (uint8_t *)str1, 4);
    FIELD(uint32_t, (uint8_t *)str2, 4) = 0;
    FIELD(uint32_t, (uint8_t *)str2, 8) = 0;
    FIELD(uint32_t, (uint8_t *)str2, 12) = 0;
    ReleaseStringRef_4511d0(ptr1);

    CALL(Sound_Play, 0x10000007, 0);

    return self;
}
