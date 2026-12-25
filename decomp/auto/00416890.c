#include "../decomp.h"

/* destructor: tears down members at +0xac (shared ref), +0x20 (string-like), +0x7c (vector), then base dtor */
GAME_FN(0x416890, THISCALL, uint32_t, BustUpReaction_Destruct, (uint8_t *self)) {
    uint8_t *ref = self + 0xac;
    uint8_t *sub = self + 0x20;
    uint8_t *vec = sub + 0x5c;
    uint32_t cur, obj, begin, end, p;
    uint8_t cnt;

    FIELD(uint32_t, ref, 0) = ADDR(SharedRef_BustUpPictureVtable);
    cur = FIELD(uint32_t, ref, 8);
    if (cur != 0) {
        if (cur == (uint32_t)ref) {
            obj = FIELD(uint32_t, ref, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
            }
        } else {
            FIELD(uint32_t, cur, 0xc) = FIELD(uint32_t, ref, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, ref, 0xc), 8) = FIELD(uint32_t, ref, 8);
        }
        FIELD(uint32_t, ref, 0xc) = 0;
        FIELD(uint32_t, ref, 8) = 0;
    }
    FIELD(uint32_t, ref, 4) = 0;
    FIELD(uint32_t, ref, 0) = ADDR(SharedRef_BaseVtable);

    cur = FIELD(uint32_t, sub, 0x80);
    if (cur != 0) {
        cnt = FIELD(uint8_t, cur - 1, 0);
        if (cnt == 0 || cnt == 0xff) {
            CALL(Mem_Free, cur - 1);
        } else {
            FIELD(uint8_t, cur - 1, 0) = (uint8_t)(cnt - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    end = FIELD(uint32_t, sub, 0x64);
    begin = FIELD(uint32_t, sub, 0x60);
    (void)end;

    CALL_THIS(AT_OwnVec_DestroyRange, vec, begin, FIELD(uint32_t, vec, 8));
    FIELD(uint32_t, vec, 8) = begin;
    p = FIELD(uint32_t, vec, 4);
    while (p != begin) {
        CALL(OwnedPtr_Delete, p, 0);
        p += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, vec, 4));
    FIELD(uint32_t, vec, 4) = 0;
    FIELD(uint32_t, vec, 8) = 0;
    FIELD(uint32_t, vec, 0xc) = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
