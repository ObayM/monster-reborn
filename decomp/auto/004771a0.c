#include "../decomp.h"

/* A rectangle drawn with moving dashes. */
GAME_FN(0x4771a0, THISCALL, uint8_t *, DashRect_Construct, (uint8_t *self)) {
    uint32_t byval[4];
    uint8_t *const S = (uint8_t *)guest_frame();
    uint8_t *edi = self + 0x14;
    uint8_t *ebp_obj = self + 0xa0;

    FIELD(uint8_t, S, 0x12) = ORIG_STACK(uint8_t, 0x12);
    FIELD(uint8_t, S, 0x13) = ORIG_STACK(uint8_t, 0x13);
    FIELD(uint32_t, S, 0x18) = (uint32_t)self;

    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, S, 0x14) = (uint32_t)edi;
    CALL(AssetList_Construct, edi);
    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, edi + 0x5c);
    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    FIELD(uint8_t, edi, 0x7c) = FIELD(uint8_t, S, 0x12);
    CALL(String_Tidy, edi + 0x7c, 0);

    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);

    CALL(Surface_Construct, ebp_obj);

    FIELD(uint32_t, self, 0x130) = 0;
    FIELD(uint8_t, self, 0x148) = 1;
    FIELD(uint32_t, self, 0x00) = ADDR(DashRect_Vtable);
    FIELD(uint32_t, self, 0x10) = (uint32_t)self;

    {
        uint32_t res1 = CALL(String_Construct, (uint8_t *)(S + 0x30), (const char *)STR(0x5ec67c, "deck_c/line.txt"), (uint8_t *)(S + 0x12));
        FIELD(uint32_t, S, 0x14) = res1;
    }

    {
        uint32_t res2 = CALL(String_Construct, (uint8_t *)(S + 0x20), (const char *)STR(0x5eb5e0, "Mege/y/"), (uint8_t *)(S + 0x13));
        uint8_t *tmp = (uint8_t *)byval;
        uint32_t src1;

        FIELD(uint32_t, S, 0x1c) = (uint32_t)tmp;
        src1 = FIELD(uint32_t, S, 0x14);
        CALL(String_Concat, tmp, res2, src1);
    }

    {
        uint32_t vt_edi = FIELD(uint32_t, edi, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt_edi, 0x00), edi,
                  FIELD(uint32_t, (uint8_t *)byval, 0x00), FIELD(uint32_t, (uint8_t *)byval, 0x04),
                  FIELD(uint32_t, (uint8_t *)byval, 0x08), FIELD(uint32_t, (uint8_t *)byval, 0x0c));
    }

    CALL(String_Tidy, S + 0x20, 1);
    CALL(String_Tidy, S + 0x30, 1);

    {
        uint32_t vt_ebp = FIELD(uint32_t, ebp_obj, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt_ebp, 0x68), ebp_obj, 3, 800, 0);
    }

    FIELD(uint32_t, S, 0x14) = 0;

    {
        uint32_t obj2 = FIELD(uint32_t, edi, 0x50);
        uint32_t vt2 = FIELD(uint32_t, (uint8_t *)obj2, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt2, 0x00), (uint8_t *)obj2, (uint32_t)(S + 0x14));
    }

    {
        uint32_t idx = FIELD(uint32_t, S, 0x14);
        uint32_t vt_edi = FIELD(uint32_t, edi, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt_edi, 0x08), edi, idx, 0xffffffffu);
    }

    {
        uint32_t idx = FIELD(uint32_t, S, 0x14);
        uint32_t arr = FIELD(uint32_t, edi, 0x28);
        uint32_t base;
        uint32_t sprite;

        FIELD(uint32_t, (uint8_t *)arr, idx * 4) = 0;

        idx = FIELD(uint32_t, S, 0x14);
        base = FIELD(uint32_t, edi, 0x60);
        sprite = FIELD(uint32_t, (uint8_t *)base, idx * 8 + 4);
        CALL(Sprite_DrawRotatedScaled, ebp_obj, sprite, 0, 0, 0x80, 0x10000, 0, 0, 0);
    }

    FIELD(uint8_t, self, 0x04) = 0;
    return self;
}
