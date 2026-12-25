#include "../decomp.h"

/* destructor: sets vtable, calls virtual slot 5, destroys the 8-byte element vector at +0x60, frees it, then calls base dtor */
GAME_FN(0x40eb30, THISCALL, uint32_t, ImageList_Destruct, (uint32_t *self)) {
    uint32_t end, begin, p, q;

    self[0] = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self, 0x7fffffff);
    begin = self[0x18];
    /* first loop (begin..begin from cmp ebx,ebx) never runs */
    end = self[0x19];
    p = begin;
    while (p != end) {
        CALL(OwnedPtr_Destruct, p);
        p += 8;
    }
    self[0x19] = begin;
    q = self[0x18];
    while (q != begin) {
        CALL(OwnedPtr_Destruct, q);
        q += 8;
    }
    CALL(Mem_Free, self[0x18]);
    self[0x18] = 0;
    self[0x19] = 0;
    self[0x1a] = 0;
    return CALL(AssetList_Destruct, self);
}
