#include "../decomp.h"

static uint32_t Sar4(uint32_t x) {
    return (x >> 4) | ((x & 0x80000000u) ? 0xF0000000u : 0u);
}

/* inserts a 16-byte element at the given position in a vector-like buffer */
GAME_FN(0x478950, THISCALL, uint32_t, Vector_InsertStringRef, (uint8_t *self, uint32_t pos, uint32_t ref)) {
    uint32_t end0 = FIELD(uint32_t, self, 0x08);
    uint32_t begin0 = FIELD(uint32_t, self, 0x04);
    uint32_t index = Sar4(pos - begin0);
    uint32_t spare = Sar4(FIELD(uint32_t, self, 0x0c) - end0);

    if (spare >= 1u) {
        uint32_t tail = Sar4(end0 - pos);
        if (tail >= 1u) {
            CALL_THIS(AT_Vector_CopyStringRefs, self, end0 - 0x10u, end0, end0);

            uint32_t end1 = FIELD(uint32_t, self, 0x08);
            CALL(Vector_AssignRefsBackward, pos, end1 - 0x10u, end1);
            CALL(SharedRef_FillRange, pos, pos + 0x10u, ref);
        } else {
            CALL_THIS(AT_Vector_CopyStringRefs, self, pos, end0, pos + 0x10u);

            uint32_t end1 = FIELD(uint32_t, self, 0x08);
            uint32_t tail2 = Sar4(end1 - pos);
            CALL_THIS(AT_Vector_FillStringRefs, self, end1, 1u - tail2, ref);

            uint32_t end2 = FIELD(uint32_t, self, 0x08);
            CALL(SharedRef_FillRange, pos, end2, ref);
        }

        uint32_t oldEnd = FIELD(uint32_t, self, 0x08);
        uint32_t oldBegin = FIELD(uint32_t, self, 0x04);
        FIELD(uint32_t, self, 0x08) = oldEnd + 0x10u;
        return oldBegin + (index << 4);
    }

    uint32_t rawNewCount;
    if (begin0 != 0u) {
        uint32_t count = Sar4(end0 - begin0);
        uint32_t growth = (count > 1u) ? count : 1u;
        rawNewCount = count + growth;
    } else {
        rawNewCount = 1u;
    }

    uint32_t allocCount = (rawNewCount & 0x80000000u) ? 0u : rawNewCount;
    uint32_t newBase = CALL(Mem_Alloc, allocCount << 4);

    uint32_t src = FIELD(uint32_t, self, 0x04);
    uint32_t dst = newBase;
    while (src != pos) {
        CALL(SharedRef_CopyString, dst, src);
        src += 0x10u;
        dst += 0x10u;
    }

    CALL(SharedRef_CopyString, dst, ref);
    dst += 0x10u;

    uint32_t endForMove = FIELD(uint32_t, self, 0x08);
    CALL_THIS(AT_Vector_CopyStringRefs, self, pos, endForMove, dst);

    uint32_t oldBegin = FIELD(uint32_t, self, 0x04);
    uint32_t oldEnd = FIELD(uint32_t, self, 0x08);
    CALL(Vector_DestroyRefs, oldBegin, oldEnd);

    uint32_t beginToFree = FIELD(uint32_t, self, 0x04);
    CALL(Mem_Free, beginToFree);

    FIELD(uint32_t, self, 0x0c) = newBase + (rawNewCount << 4);

    uint32_t countResult = CALL(Vector_CountRefs, self);
    FIELD(uint32_t, self, 0x04) = newBase;
    FIELD(uint32_t, self, 0x08) = newBase + ((countResult + 1u) << 4);

    return newBase + (index << 4);
}
