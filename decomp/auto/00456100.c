#include "../decomp.h"

/* constructs a duel effect layer object and initializes its strings */
GAME_FN(0x456100, THISCALL, uint32_t, LayerLabel_Construct, (uint8_t *self)) {
    uint32_t strs[8]; /* [0..3] = second string, [4..7] = first string */
    uint8_t allocs[2];
    uint32_t temp[4];
    uint8_t *strB = (uint8_t *)&strs[0];
    uint8_t *strA = (uint8_t *)&strs[4];
    uint32_t retA, retB, vtbl, vfn, pval;
    uint8_t u;

    CALL(ScreenObject_Construct, self, 4);

    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;

    CALL(AssetList_Construct, (uint8_t *)self + 0x18);

    u = ORIG_STACK(uint8_t, 0x12);
    allocs[0] = u;
    allocs[1] = ORIG_STACK(uint8_t, 0x13);

    FIELD(uint8_t, self, 0x74) = u;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint8_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint8_t, self, 0x94) = u;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x18) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(LayerLabel_Vtable);

    retA = CALL(String_Construct, strA, (uint8_t *)STR(0x5ebdf8, "duel/effect/layerfont.txt"), &allocs[0]);
    retB = CALL(String_Construct, strB, (uint8_t *)STR(0x5eb5e0, "Mege/y/"), &allocs[1]);

    CALL(String_Concat, (uint8_t *)temp, retB, retA);

    vtbl = FIELD(uint32_t, self, 0x18);
    vfn = FIELD(uint32_t, (void *)vtbl, 0);
    {
        uint32_t t0 = temp[0];
        uint32_t t1 = temp[1];
        uint32_t t2 = temp[2];
        uint32_t t3 = temp[3];
        CALL_THIS(vfn, (uint8_t *)self + 0x18, t0, t1, t2, t3);
    }

    CALL(String_Tidy, strB, 1);

    pval = strs[5];
    if (pval != 0) {
        uint8_t *p = (uint8_t *)(pval - 1);
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }

    return (uint32_t)self;
}
