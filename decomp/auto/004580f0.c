#include "../decomp.h"

/* initializes an effect/visual object from a packed descriptor and creates its subresources */
static void Call45c140_Ret64(uint32_t a, uint32_t b, uint32_t c, uint32_t *lo, uint32_t *hi)
{
    unsigned long long r =
        CALL64(Place_GetScreenPos, a, b, c);
    *lo = (uint32_t)r;
    *hi = (uint32_t)(r >> 32);
}

/* One letter of the Destiny Board appearing. */
GAME_FN(0x4580f0, THISCALL, uint32_t *, BoardEffect_Construct,
        (uint32_t *self, int32_t arg1, uint16_t *arg2, uint32_t arg3))
{
    uint8_t *base = (uint8_t *)self;
    uint8_t *edi;
    uint8_t *ebp;
    uint32_t s1ret;
    uint32_t s2ret;
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t tmp[4];
    int32_t local14;
    int32_t local18;
    uint32_t index;
    uint8_t bl;

    CALL(ScreenObject_Construct, self, 1);

    edi = base + 0x24;
    CALL(ImageList_ConstructBase, edi);
    CALL(Vector_Construct, edi + 0x5c);

    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    CALL(Vector_ConstructWithAlloc, edi + 0x7c, &ORIG_STACK(uint8_t, 0x12));
    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);

    ebp = base + 0xb0;
    CALL(Surface_Construct, ebp);

    FIELD(uint32_t, self, 0x00) = ADDR(BoardEffect_Vtable);

    {
        uint16_t w = *arg2;
        uint32_t a = (uint32_t)(w & 1);
        uint32_t b = (uint32_t)((w >> 1) & 0x1f);
        uint32_t c = (uint32_t)((w >> 6) & 0xff);
        Call45c140_Ret64(a, b, c,
                         (uint32_t *)(base + 0x1c),
                         (uint32_t *)(base + 0x20));
    }

    s1ret = CALL(String_Construct, str1, (const char *)STR(0x5ebe2c, "duel/effect/vija.txt"), &ORIG_STACK(uint8_t, 0x12));
    s2ret = CALL(String_Construct, str2, (const char *)STR(0x5eb5e0, "Mege/y/"), &ORIG_STACK(uint8_t, 0x13));

    CALL(String_Concat, tmp, s2ret, s1ret);

    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, edi, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x00), edi, tmp[0], tmp[1], tmp[2], tmp[3]);
    }

    CALL(String_Tidy, str2, 1);
    CALL(String_Tidy, str1, 1);

    {
        int32_t rem = arg1 % 5;
        bl = (uint8_t)arg3;

        FIELD(uint8_t, self, 0x18) = bl;
        FIELD(int32_t, self, 0x14) = rem;

        if (bl == 0) {
            FIELD(int32_t, self, 0x10) = -4;
        } else {
            FIELD(int32_t, self, 0x10) = -4 - rem * 0x48;
        }

        FIELD(uint32_t, self, 0x08) = 3;

        {
            uint16_t w = *arg2;
            if ((w & 0x3e) == 0x16) {
                FIELD(uint32_t, self, 0x0c) = (((w >> 6) & 0xff) << 4) + 0x201;
            } else {
                FIELD(uint32_t, self, 0x0c) = 0x120;
            }
        }
    }

    index = 3;

    {
        uint8_t *obj = (uint8_t *)FIELD(uint32_t, edi, 0x50);
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, obj, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x00), obj, &index);
    }

    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, edi, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x08), edi, index, 0xffffffffu);
    }

    {
        uint8_t *arr1 = (uint8_t *)FIELD(uint32_t, edi, 0x28);
        FIELD(uint32_t, arr1, index * 4u) = 0;
    }

    {
        uint8_t *arr2 = (uint8_t *)FIELD(uint32_t, edi, 0x60);
        uint8_t *inner = (uint8_t *)FIELD(uint32_t, arr2, index * 8u + 4u);
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, inner, 0x00);
        CALL_THIS(FIELD(uint32_t, vt, 0x38), inner, &local14, &local18);
    }

    {
        uint8_t *p = (uint8_t *)FIELD(uint32_t, self, 0x2c);
        int32_t raw = FIELD(int32_t, p, 0x1c);
        int32_t divisor = raw / 1000;
        int32_t q = local14 / divisor;

        local14 = q;

        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, ebp, 0x00);
            CALL_THIS(FIELD(uint32_t, vt, 0x68), ebp, (uint32_t)q, (uint32_t)local18, 1);
        }
    }

    FIELD(uint8_t, self, 0x12a) = 1;

    CALL(Sound_Play, 0x10000022u + (bl != 0 ? 1u : 0u), 0);

    return self;
}
