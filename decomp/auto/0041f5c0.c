#include "../types/asset_list.h"
#include "../types/chain_mark.h"

/* Constructs a chain mark; the first time, initializes the global pictures list and loads its entries. */
GAME_FN(0x41f5c0, THISCALL, uint32_t *, ChainMark_Construct, (ChainMark *self, CardSpot *spot, int32_t number)) {
    CALL(ScreenObject_Construct, self, 1);

    self->number = number;
    self->time = 0;
    self->resume = 0;
    uint16_t spot_word = spot->word;
    self->vtbl = ADDR(ChainMark_Vtable);
    self->spot.word = spot_word;

    uint32_t old_refs = ChainMark_Refs;
    ChainMark_Refs = old_refs + 1;

    if (old_refs == 0) {
        uint8_t *pictures = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (pictures != 0) {
            CALL(AssetList_Construct, pictures);
            *(uint32_t *)pictures = ADDR(ImageList_BaseVtable);
            CALL(Vector_Construct, pictures + 0x5c);
            *(uint32_t *)pictures = ADDR(ImageList_Vtable);
            *(uint8_t  *)(pictures + 0x6c) = 0;
            *(uint32_t *)(pictures + 0x78) = 0;
            *(uint32_t *)(pictures + 0x74) = 0;
            *(uint32_t *)(pictures + 0x70) = 0;
            *(uint8_t  *)(pictures + 0x7c) = (uint8_t)number;
            CALL(String_Tidy, pictures + 0x7c, 0);
            *(uint32_t *)pictures = ADDR(Layout_Vtable);
        } else {
            pictures = 0;
        }

        uint32_t allocslot = (uint32_t)pictures;
        ChainMark_Pictures = (uint32_t)pictures;

        uint32_t file_name[4]; /* stack string object, "duel/chain/chain.txt" */
        uint32_t base_name[4]; /* stack string object, "Mege/y/" */
        uint32_t full_name[4]; /* 16-byte temporary passed by value below */

        uint32_t file = CALL(String_Construct, file_name, STR(0x5eb940, "duel/chain/chain.txt"), (uint32_t)&allocslot);

        uint8_t dummy = ORIG_STACK(uint8_t, 0x13);
        uint32_t base = CALL(String_Construct, base_name, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy);

        CALL(String_Concat, (uint32_t)full_name, base, file);

        volatile uint32_t *name = full_name;
        uint32_t w0 = name[0], w1 = name[1], w2 = name[2], w3 = name[3];
        VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, w0, w1, w2, w3);

        CALL(String_Tidy, base_name, 1);
        CALL(String_Tidy, file_name, 1);

        uint8_t *chain = (uint8_t *)ChainMark_Pictures;
        int32_t count = (int32_t)VCALL(chain, 0x24);
        for (int32_t i = 0; i < count; ++i) {
            VCALL(chain, ASSETLIST_USE, i, -1);
            count = (int32_t)VCALL(chain, 0x24);
        }
    }

    self->layer = number + 0x120;
    CALL(Sound_Play, 0x1000001e, 0);

    return (uint32_t *)self;
}
