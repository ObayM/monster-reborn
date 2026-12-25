#include "../decomp.h"

/* destructor: tears down shared-ref at +0x9c, refcounted string at +0x90, vector at +0x70, then base dtors */
GAME_FN(0x448080, THISCALL, uint32_t, Button_Destruct, (uint8_t *self)) {
    uint8_t *base = self + 0x10;
    uint8_t *sr = self + 0x9c;
    uint8_t *vec = base + 0x5c;
    uint32_t ebx, ebp;
    uint32_t p;

    FIELD(uint32_t, sr, 0) = ADDR(InputRef_Vtable);
    p = FIELD(uint32_t, sr, 8);
    if (p != 0) {
        if (p == (uint32_t)sr) {
            uint32_t obj = FIELD(uint32_t, sr, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x24), obj, 1);
            }
        } else {
            FIELD(uint32_t, p, 0xc) = FIELD(uint32_t, sr, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, sr, 0xc), 8) = FIELD(uint32_t, sr, 8);
        }
        FIELD(uint32_t, sr, 0xc) = 0;
        FIELD(uint32_t, sr, 8) = 0;
    }
    FIELD(uint32_t, sr, 4) = 0;
    FIELD(uint32_t, sr, 0) = ADDR(BaseRef_Vtable);

    p = FIELD(uint32_t, base, 0x80);
    if (p != 0) {
        uint8_t c = FIELD(uint8_t, p - 1, 0);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, base, 0x80) = 0;
    FIELD(uint32_t, base, 0x84) = 0;
    FIELD(uint32_t, base, 0x88) = 0;
    FIELD(uint32_t, base, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), base, 0x7fffffff);

    ebp = FIELD(uint32_t, base, 0x64);
    ebx = FIELD(uint32_t, base, 0x60);
    (void)ebp;
    CALL_THIS(AT_OwnVec_DestroyRange, vec, ebx, FIELD(uint32_t, vec, 8));
    FIELD(uint32_t, vec, 8) = ebx;
    ebp = FIELD(uint32_t, vec, 4);
    while (ebp != ebx) {
        CALL(OwnedPtr_Delete, ebp, 0);
        ebp += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, vec, 4));
    FIELD(uint32_t, vec, 4) = 0;
    FIELD(uint32_t, vec, 8) = 0;
    FIELD(uint32_t, vec, 0xc) = 0;
    CALL(AssetList_Destruct, base);
    return CALL(ScreenObject_Destruct, self);
}
