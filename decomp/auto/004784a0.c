#include "../decomp.h"

/* vector<16-byte element>::insert(pos, const value&): returns pointer to inserted element */
GAME_FN(0x4784a0, THISCALL, uint32_t, Vector_InsertTileRef, (uint8_t *self, uint32_t pos, uint32_t val)) {
    uint32_t start = FIELD(uint32_t, self, 4);
    uint32_t finish = FIELD(uint32_t, self, 8);
    int32_t idx = ((int32_t)(pos - start)) >> 4;

    if ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - finish)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(finish - pos)) >> 4) >= 1) {
            CALL_THIS(AT_Vector_CopyTileRefs, self, finish - 0x10, finish, finish);
            CALL(Vector_AssignRefsBackward, pos, FIELD(uint32_t, self, 8) - 0x10, FIELD(uint32_t, self, 8));
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        } else {
            CALL_THIS(AT_Vector_CopyTileRefs, self, pos, finish, pos + 0x10);
            uint32_t f = FIELD(uint32_t, self, 8);
            int32_t c = 1 - (((int32_t)(f - pos)) >> 4);
            CALL_THIS(AT_Vector_FillTileRefs, self, f, (uint32_t)c, val);
            CALL(SharedRef_FillRange, pos, FIELD(uint32_t, self, 8), val);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return (uint32_t)(idx * 0x10) + FIELD(uint32_t, self, 4);
    }

    int32_t c;
    if (start == 0 || (c = ((int32_t)(finish - start)) >> 4, (uint32_t)c <= 1)) {
        c = 1;
    }
    int32_t cur;
    if (start == 0) cur = 0;
    else cur = ((int32_t)(finish - start)) >> 4;
    int32_t n = cur + c;
    int32_t m = n;
    if (m < 0) m = 0;
    uint32_t buf = CALL(Mem_Alloc, (uint32_t)(m << 4));
    uint32_t dst = buf;
    uint32_t src = FIELD(uint32_t, self, 4);
    while (src != pos) {
        CALL(SharedRef_CopyTile, dst, src);
        src += 0x10;
        dst += 0x10;
    }
    CALL(SharedRef_CopyTile, dst, val);
    dst += 0x10;
    CALL_THIS(AT_Vector_CopyTileRefs, self, pos, FIELD(uint32_t, self, 8), dst);
    CALL_THIS(AT_Vector_DestroyRefs, self, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 0xc) = (uint32_t)(n << 4) + buf;
    uint32_t r = CALL(Vector_CountRefs, self);
    FIELD(uint32_t, self, 4) = buf;
    FIELD(uint32_t, self, 8) = (r + 1) * 0x10 + buf;
    return (uint32_t)(idx * 0x10) + buf;
}
