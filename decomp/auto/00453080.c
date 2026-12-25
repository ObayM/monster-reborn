#include "../decomp.h"

/* destructor-like cleanup: release refcounted name, reset vtable/base, destroy and free vector, then call base dtors */
GAME_FN(0x453080, THISCALL, uint32_t, DisableEffect_Destruct, (uint8_t *self)) {
    uint8_t *base = self + 0x18;
    uint32_t p = FIELD(uint32_t, self, 0x98);

    if (p != 0) {
        uint8_t *rc = (uint8_t *)(p - 1);
        uint8_t v = *rc;
        if (v == 0 || v == 0xff) {
            CALL(Mem_Free, (uint32_t)rc);
        } else {
            *rc = (uint8_t)(v - 1);
        }
    }

    FIELD(uint32_t, base, 0x80) = 0; /* 0x98 */
    FIELD(uint32_t, base, 0x84) = 0; /* 0x9c */
    FIELD(uint32_t, base, 0x88) = 0; /* 0xa0 */
    FIELD(uint32_t, base, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), base, 0x7fffffff);

    /* the following loop at 0x45310a is unreachable: it starts with cmp edi,edi / je */
    {
        uint32_t end = FIELD(uint32_t, base, 0x64);
        uint32_t begin = FIELD(uint32_t, base, 0x60);
        uint8_t *q = (uint8_t *)begin;
        uint8_t *qend = (uint8_t *)end;
        while (q != qend) {
            CALL(OwnedPtr_Delete, q, 0);
            q += 8;
        }
        FIELD(uint32_t, base, 0x64) = begin;
        for (uint32_t c = FIELD(uint32_t, base, 0x60); c != begin; c += 8) CALL(OwnedPtr_Delete, c, 0);
    }

    CALL(Mem_Free, FIELD(uint32_t, base, 0x60));
    FIELD(uint32_t, base, 0x60) = 0;
    FIELD(uint32_t, base, 0x64) = 0;
    FIELD(uint32_t, base, 0x68) = 0;
    CALL(AssetList_Destruct, base);
    return CALL(ScreenObject_Destruct, self);
}
