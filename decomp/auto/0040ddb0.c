#include "../decomp.h"

/* destructor-like teardown: releases refcounted string at +0x80, then destroys the 8-byte element array at +0x60 and calls the base cleanup */
GAME_FN(0x40ddb0, THISCALL, uint32_t, Layout_Destruct, (uint32_t *self)) {
    uint32_t p = self[0x20];
    if (p != 0) {
        uint8_t *rc = (uint8_t *)(p - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    self[0x20] = 0;
    self[0x21] = 0;
    self[0x22] = 0;
    self[0] = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self, 0x7fffffff);

    uint32_t first = self[0x18];
    uint32_t last = self[0x19];
    uint32_t it = first;
    if (it != last) {
        do {
            CALL(OwnedPtr_Delete, it, 0);
            it += 8;
        } while (it != last);
    }
    self[0x19] = first;
    {
        uint32_t cur = self[0x18];
        while (cur != first) {
            CALL(OwnedPtr_Destruct, cur);
            cur += 8;
        }
    }
    CALL(Mem_Free, self[0x18]);
    self[0x18] = 0;
    self[0x19] = 0;
    self[0x1a] = 0;
    return CALL(AssetList_Destruct, self);
}
