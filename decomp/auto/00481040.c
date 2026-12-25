#include "../decomp.h"

static void ReleaseStringBuffer_481040(uint32_t p)
{
    if (p != 0) {
        uint8_t *base = (uint8_t *)(p - 1);
        uint8_t c = *base;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)base);
        } else {
            *base = (uint8_t)(c - 1);
        }
    }
}

/* constructs the duel phase object: base tables, script path strings, and cached state */
GAME_FN(0x481040, THISCALL, uint32_t *, PhaseButtons_Construct, (uint32_t *self, uint32_t param_2)) {
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t tmp[4];
    uint32_t retA, retB;
    uint32_t alloc1 = param_2;
    uint8_t alloc2[4];
    uint8_t *sub;
    uint32_t vtbl, fn;

    CALL(ScreenObject_Construct, self, 1);
    CALL(PhaseName_Construct, (uint8_t *)self + 0x10);

    sub = (uint8_t *)self + 0xb8;
    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)param_2;
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0x00) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x144) = param_2;
    FIELD(uint32_t, self, 0x148) = 0xffffffff;
    FIELD(uint32_t, self, 0x154) = 0xffffffff;
    FIELD(uint32_t, self, 0x00) = ADDR(PhaseButtons_Vtable);

    Phase_Buttons = (uint32_t)self;
    FIELD(uint32_t, self, 0x0c) = 0xf0;

    alloc2[0] = ORIG_STACK(uint8_t, 0x13);
    alloc2[1] = (uint8_t)((uint32_t)self);
    alloc2[2] = (uint8_t)((uint32_t)self >> 8);
    alloc2[3] = (uint8_t)((uint32_t)self >> 16);

    retA = CALL(String_Construct, strA, (uint32_t)STR(0x5ec788, "duel/phase/phase.txt"), (uint32_t)&alloc1);
    retB = CALL(String_Construct, strB, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&alloc2);

    CALL(String_Concat, (uint32_t)tmp, retB, retA);

    vtbl = FIELD(uint32_t, sub, 0x00);
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, sub,
              FIELD(uint32_t, tmp, 0x00), FIELD(uint32_t, tmp, 0x04),
              FIELD(uint32_t, tmp, 0x08), FIELD(uint32_t, tmp, 0x0c));

    ReleaseStringBuffer_481040(FIELD(uint32_t, strB, 0x04));
    {
        uint32_t pA = FIELD(uint32_t, strA, 0x04);
        FIELD(uint32_t, strB, 0x04) = 0;
        FIELD(uint32_t, strB, 0x08) = 0;
        FIELD(uint32_t, strB, 0x0c) = 0;
        ReleaseStringBuffer_481040(pA);
    }

    FIELD(uint32_t, self, 0x14c) = 0x100;
    FIELD(uint32_t, self, 0x150) = 0x200;
    return self;
}
