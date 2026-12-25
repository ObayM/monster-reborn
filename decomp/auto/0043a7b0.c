#include "../decomp.h"

/* tears down an object's sub-objects and releases its shared-ref slots */
GAME_FN(0x43a7b0, THISCALL, void, ScrollBar_Destruct, (uint8_t *self)) {
    uint32_t p;
    uint8_t *s;
    uint8_t *q;
    uint32_t eax;

    p = FIELD(uint32_t, self, 0xe4);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    s = self + 0x64;
    FIELD(uint32_t, s, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), s, 0x7fffffff);

    {
        uint8_t *v = s + 0x5c;
        uint32_t last = FIELD(uint32_t, s, 0x64);
        uint32_t first = FIELD(uint32_t, s, 0x60);
        CALL(OwnVec_Erase, v, first, last);
        CALL(OwnVec_Clear, v);
    }
    CALL(AssetList_Destruct, s);

    FIELD(uint32_t, self, 0x00) = ADDR(Control_Vtable);
    q = self + 4;
    FIELD(uint32_t, q, 0x00) = ADDR(SharedRef_MouseVtable);
    eax = FIELD(uint32_t, q, 0x08);
    if (eax != 0) {
        if ((uint8_t *)eax == q) {
            uint32_t obj = FIELD(uint32_t, q, 0x04);
            if (obj != 0) {
                uint32_t vt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vt + 0x24), obj, 1);
            }
        } else {
            uint8_t *e = (uint8_t *)eax;
            uint32_t prev = FIELD(uint32_t, q, 0x0c);
            FIELD(uint32_t, e, 0x0c) = prev;
            prev = FIELD(uint32_t, q, 0x0c);
            eax = FIELD(uint32_t, q, 0x08);
            FIELD(uint32_t, (uint8_t *)prev, 0x08) = eax;
        }
        FIELD(uint32_t, q, 0x0c) = 0;
        FIELD(uint32_t, q, 0x08) = 0;
    }
    FIELD(uint32_t, q, 0x04) = 0;
    FIELD(uint32_t, q, 0x00) = ADDR(SharedRef_BaseVtable);
}
