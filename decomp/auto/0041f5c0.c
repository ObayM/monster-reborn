#include "../decomp.h"

/* Constructs a chain object; the first time, initializes the global chain object and loads its entries. */
GAME_FN(0x41f5c0, THISCALL, uint32_t *, ChainMark_Construct, (uint32_t *self, uint32_t *spot, int32_t number)) {
    CALL(ScreenObject_Construct, self, 1);

    *(uint32_t *)((uint8_t *)self + 0x14) = (uint32_t)number;
    *(uint32_t *)((uint8_t *)self + 0x10) = 0;
    *(uint8_t  *)((uint8_t *)self + 0x18) = 0;
    uint16_t word = *(const uint16_t *)spot;
    *(uint32_t *)self = ADDR(ChainMark_Vtable);
    *(uint16_t *)((uint8_t *)self + 0x1a) = word;

    uint32_t old = ChainMark_Refs;
    ChainMark_Refs = old + 1;

    if (old == 0) {
        uint8_t *list = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (list != 0) {
            CALL(AssetList_Construct, list);
            *(uint32_t *)list = ADDR(ImageList_BaseVtable);
            CALL(Vector_Construct, list + 0x5c);
            *(uint32_t *)list = ADDR(ImageList_Vtable);
            *(uint8_t  *)(list + 0x6c) = 0;
            *(uint32_t *)(list + 0x78) = 0;
            *(uint32_t *)(list + 0x74) = 0;
            *(uint32_t *)(list + 0x70) = 0;
            *(uint8_t  *)(list + 0x7c) = (uint8_t)number;
            CALL(String_Tidy, list + 0x7c, 0);
            *(uint32_t *)list = ADDR(Layout_Vtable);
        } else {
            list = 0;
        }

        uint32_t allocslot = (uint32_t)list;
        ChainMark_Pictures = (uint32_t)list;

        uint32_t file_name[4]; /* stack string object, "duel/chain/chain.txt" */
        uint32_t base_name[4]; /* stack string object, "Mege/y/" */
        uint32_t full_name[4]; /* 16-byte temporary passed by value below */

        uint32_t file = CALL(String_Construct, file_name, STR(0x5eb940, "duel/chain/chain.txt"), (uint32_t)&allocslot);

        uint8_t dummy = ORIG_STACK(uint8_t, 0x13);
        uint32_t base = CALL(String_Construct, base_name, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy);

        CALL(String_Concat, (uint32_t)full_name, base, file);

        volatile uint32_t *name = full_name;
        uint32_t d0 = name[0], d1 = name[1], d2 = name[2], d3 = name[3];
        uint32_t *vtbl = *(uint32_t **)list;
        CALL_THIS(vtbl[0], list, d0, d1, d2, d3);

        CALL(String_Tidy, base_name, 1);
        CALL(String_Tidy, file_name, 1);

        uint8_t *chain = (uint8_t *)ChainMark_Pictures;
        int32_t i = 0;
        uint32_t *vtbl2 = *(uint32_t **)chain;
        int32_t count = (int32_t)CALL_THIS(vtbl2[0x24 / 4], chain);
        if (count > 0) {
            do {
                uint32_t *vtbl3 = *(uint32_t **)chain;
                CALL_THIS(vtbl3[0x08 / 4], chain, (uint32_t)i, 0xffffffffu);
                ++i;
                vtbl3 = *(uint32_t **)chain;
                count = (int32_t)CALL_THIS(vtbl3[0x24 / 4], chain);
            } while (i < count);
        }
    }

    *(uint32_t *)((uint8_t *)self + 0xc) = (uint32_t)number + 0x120;
    CALL(Sound_Play, 0x1000001e, 0);

    return self;
}
