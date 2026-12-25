#include "../decomp.h"

/* Constructs a chain object; the first time, initializes the global chain object and loads its entries. */
GAME_FN(0x41f5c0, THISCALL, uint32_t *, ChainMark_Construct, (uint32_t *self, uint32_t *param2, int32_t param3)) {
    CALL(ScreenObject_Construct, self, 1);

    *(uint32_t *)((uint8_t *)self + 0x14) = (uint32_t)param3;
    *(uint32_t *)((uint8_t *)self + 0x10) = 0;
    *(uint8_t  *)((uint8_t *)self + 0x18) = 0;
    uint16_t w = *(const uint16_t *)param2;
    *(uint32_t *)self = ADDR(ChainMark_Vtable);
    *(uint16_t *)((uint8_t *)self + 0x1a) = w;

    uint32_t old = ChainMark_Refs;
    ChainMark_Refs = old + 1;

    if (old == 0) {
        uint8_t *esi = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (esi != 0) {
            CALL(AssetList_Construct, esi);
            *(uint32_t *)esi = ADDR(ImageList_BaseVtable);
            CALL(Vector_Construct, esi + 0x5c);
            *(uint32_t *)esi = ADDR(ImageList_Vtable);
            *(uint8_t  *)(esi + 0x6c) = 0;
            *(uint32_t *)(esi + 0x78) = 0;
            *(uint32_t *)(esi + 0x74) = 0;
            *(uint32_t *)(esi + 0x70) = 0;
            *(uint8_t  *)(esi + 0x7c) = (uint8_t)param3;
            CALL(String_Tidy, esi + 0x7c, 0);
            *(uint32_t *)esi = ADDR(Layout_Vtable);
        } else {
            esi = 0;
        }

        uint32_t allocslot = (uint32_t)esi;
        ChainMark_Pictures = (uint32_t)esi;

        uint32_t str1[4]; /* stack string object, "duel/chain/chain.txt" */
        uint32_t str2[4]; /* stack string object, "Mege/y/" */
        uint32_t tmp[4];  /* 16-byte temporary passed by value below */

        uint32_t ret1 = CALL(String_Construct, str1, STR(0x5eb940, "duel/chain/chain.txt"), (uint32_t)&allocslot);

        uint8_t dummy = ORIG_STACK(uint8_t, 0x13);
        uint32_t ret2 = CALL(String_Construct, str2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy);

        CALL(String_Concat, (uint32_t)tmp, ret2, ret1);

        volatile uint32_t *ptmp = tmp;
        uint32_t d0 = ptmp[0], d1 = ptmp[1], d2 = ptmp[2], d3 = ptmp[3];
        uint32_t *ovt = *(uint32_t **)esi;
        CALL_THIS(ovt[0], esi, d0, d1, d2, d3);

        CALL(String_Tidy, str2, 1);
        CALL(String_Tidy, str1, 1);

        uint8_t *chain = (uint8_t *)ChainMark_Pictures;
        int32_t i = 0;
        uint32_t *vt = *(uint32_t **)chain;
        int32_t cnt = (int32_t)CALL_THIS(vt[0x24 / 4], chain);
        if (cnt > 0) {
            do {
                uint32_t *vt2 = *(uint32_t **)chain;
                CALL_THIS(vt2[0x08 / 4], chain, (uint32_t)i, 0xffffffffu);
                ++i;
                vt2 = *(uint32_t **)chain;
                cnt = (int32_t)CALL_THIS(vt2[0x24 / 4], chain);
            } while (i < cnt);
        }
    }

    *(uint32_t *)((uint8_t *)self + 0xc) = (uint32_t)param3 + 0x120;
    CALL(Sound_Play, 0x1000001e, 0);

    return self;
}
