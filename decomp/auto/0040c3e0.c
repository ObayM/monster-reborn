#include "../decomp.h"

/* vector insert for 16-byte elements: inserts *value at pos, growing the buffer if needed, returns pointer to the inserted element */
GAME_FN(0x40c3e0, THISCALL, uint32_t, Vector_InsertEffectRef, (uint8_t *self, uint32_t pos, uint32_t value)) {
    uint32_t begin = FIELD(uint32_t, self, 4);
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t capEnd = FIELD(uint32_t, self, 0xc);
    int32_t idx = ((int32_t)(pos - begin)) >> 4;
    int32_t room = ((int32_t)(capEnd - end)) >> 4;

    if ((uint32_t)room >= 1) {
        int32_t after = ((int32_t)(end - pos)) >> 4;
        if ((uint32_t)after >= 1) {
            CALL_THIS(AT_Vector_CopyEffectRefs, self, end - 0x10, end, end);
            CALL(Vector_AssignRefsBackward, pos, FIELD(uint32_t, self, 8) - 0x10, FIELD(uint32_t, self, 8));
            CALL(SharedRef_FillRange, pos, pos + 0x10, value);
        } else {
            CALL_THIS(AT_Vector_CopyEffectRefs, self, pos, end, pos + 0x10);
            CALL_THIS(AT_SharedRef_FillEffect, self, FIELD(uint32_t, self, 8), (uint32_t)(1 - (((int32_t)(FIELD(uint32_t, self, 8) - pos)) >> 4)), value);
            CALL(SharedRef_FillRange, pos, FIELD(uint32_t, self, 8), value);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return (uint32_t)idx * 16 + FIELD(uint32_t, self, 4);
    } else {
        int32_t c, cnt, total, n;
        uint32_t mem, dst, p;
        if (begin == 0) {
            c = 1;
        } else {
            c = ((int32_t)(end - begin)) >> 4;
            if (!((uint32_t)c > 1)) c = 1;
        }
        if (begin == 0) cnt = 0;
        else cnt = ((int32_t)(end - begin)) >> 4;
        total = cnt + c;
        n = total;
        if (n < 0) n = 0;
        mem = CALL(Mem_Alloc, (uint32_t)n << 4);
        dst = mem;
        for (p = FIELD(uint32_t, self, 4); p != pos; p += 0x10) {
            CALL(SharedRef_CopyEffect, dst, p);
            dst += 0x10;
        }
        CALL(SharedRef_CopyEffect, dst, value);
        dst += 0x10;
        CALL_THIS(AT_Vector_CopyEffectRefs, self, pos, FIELD(uint32_t, self, 8), dst);
        CALL_THIS(AT_Vector_DestroyRefs, self, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        FIELD(uint32_t, self, 0xc) = (uint32_t)total * 16 + mem;
        {
            int32_t r = (int32_t)CALL(Vector_CountRefs, self);
            FIELD(uint32_t, self, 4) = mem;
            FIELD(uint32_t, self, 8) = (uint32_t)(r + 1) * 16 + mem;
        }
        return (uint32_t)idx * 16 + mem;
    }
}
