#include "../decomp.h"

/* releases the object's counted allocation, destroys subobjects, and resets its bases */
GAME_FN(0x47ce00, THISCALL, void, AlbumScrollBar_Destruct, (void *self))
{
    uint8_t *p = (uint8_t *)self;
    uint32_t ref = *(uint32_t *)(p + 0xe4);

    if (ref != 0) {
        uint8_t *q = (uint8_t *)(ref - 1);
        uint8_t c = *q;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, q);
        } else {
            *q = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(p + 0xe4) = 0;
    *(uint32_t *)(p + 0xe8) = 0;
    *(uint32_t *)(p + 0xec) = 0;

    *(uint32_t *)(p + 0x64) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), p + 0x64, 0x7fffffffU);

    uint32_t last = *(uint32_t *)(p + 0xc8);
    uint32_t first = *(uint32_t *)(p + 0xc4);
    CALL(OwnVec_Erase, p + 0xc0, first, last);
    CALL(OwnVec_Clear, p + 0xc0);
    CALL(AssetList_Destruct, p + 0x64);

    *(uint32_t *)(p + 0x00) = ADDR(Control_Vtable);
    *(uint32_t *)(p + 0x04) = ADDR(SharedRef_MouseVtable);

    uint32_t link = *(uint32_t *)(p + 0x0c);
    if (link != 0) {
        if (link == (uint32_t)(p + 0x04)) {
            uint32_t obj = *(uint32_t *)(p + 0x08);
            if (obj != 0) {
                uint32_t vt = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)(vt + 0x24);
                CALL_THIS(fn, (void *)obj, 1U);
            }
        } else {
            uint32_t prev1 = *(uint32_t *)(p + 0x10);
            *(uint32_t *)(link + 0x0c) = prev1;
            uint32_t prev2 = *(uint32_t *)(p + 0x10);
            uint32_t link2 = *(uint32_t *)(p + 0x0c);
            *(uint32_t *)(prev2 + 0x08) = link2;
        }
        *(uint32_t *)(p + 0x10) = 0;
        *(uint32_t *)(p + 0x0c) = 0;
    }

    *(uint32_t *)(p + 0x08) = 0;
    *(uint32_t *)(p + 0x04) = ADDR(SharedRef_BaseVtable);
}
