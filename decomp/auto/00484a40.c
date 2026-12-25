#include "../decomp.h"

/* Releases the object's shared-reference, string, and container members before the final subobject cleanup. */
GAME_FN(0x484a40, THISCALL, uint32_t, Balloon_Destruct, (uint8_t *self)) {
    uint32_t next;
    uint32_t obj32;
    uint32_t x, y, z;
    uint32_t vtbl, fn;
    uint8_t *sub;
    uint8_t *s;
    uint8_t *hdr;
    uint8_t c;
    uint32_t val78, val7c, res, old_end;
    uint8_t *vec;
    uint8_t *cur;
    uint8_t *limit;
    uint32_t p;

    FIELD(uint32_t, self, 0xa8) = ADDR(SharedRef_TextLayoutVtable);
    next = FIELD(uint32_t, self, 0xb0);
    if (next != 0) {
        if ((uint8_t *)next == self + 0xa8) {
            obj32 = FIELD(uint32_t, self, 0xac);
            if (obj32 != 0) {
                vtbl = *(uint32_t *)obj32;
                fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, (void *)obj32, 1);
            }
        } else {
            x = FIELD(uint32_t, self, 0xb4);
            FIELD(uint32_t, (uint8_t *)next, 0xc) = x;
            y = FIELD(uint32_t, self, 0xb4);
            z = FIELD(uint32_t, self, 0xb0);
            FIELD(uint32_t, (uint8_t *)y, 0x8) = z;
        }
        FIELD(uint32_t, self, 0xb4) = 0;
        FIELD(uint32_t, self, 0xb0) = 0;
    }
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xa8) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0xa4) = ADDR(TextLayoutRef_BaseVtable);

    sub = self + 0x18;
    s = (uint8_t *)FIELD(uint32_t, sub, 0x80);
    if (s != 0) {
        hdr = s - 1;
        c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0x0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffff);

    val78 = FIELD(uint32_t, sub, 0x60);
    val7c = FIELD(uint32_t, sub, 0x64);
    vec = sub + 0x5c;
    res = CALL(Vector8_MoveObjects, val7c, val7c, val78);
    old_end = FIELD(uint32_t, vec, 0x8);
    CALL_THIS(AT_OwnVec_DestroyRange, vec, res, old_end);
    FIELD(uint32_t, vec, 0x8) = res;

    limit = (uint8_t *)res;
    cur = (uint8_t *)FIELD(uint32_t, vec, 0x4);
    while (cur != limit) {
        CALL(OwnedPtr_Delete, cur, 0);
        cur += 8;
    }
    p = FIELD(uint32_t, vec, 0x4);
    CALL(Mem_Free, p);
    FIELD(uint32_t, vec, 0x4) = 0;
    FIELD(uint32_t, vec, 0x8) = 0;
    FIELD(uint32_t, vec, 0xc) = 0;
    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
