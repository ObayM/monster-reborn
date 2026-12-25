#include "../decomp.h"

/* vector<16-byte element>::insert(pos, const elem *val): returns pointer to inserted element */
GAME_FN(0x544190, THISCALL, uint32_t, Vector_InsertArchive, (uint8_t *self, uint32_t pos, uint32_t val)) {
    uint32_t first = FIELD(uint32_t, self, 4);
    uint32_t last = FIELD(uint32_t, self, 8);
    uint32_t cap = FIELD(uint32_t, self, 0xc);
    int32_t index = ((int32_t)(pos - first)) >> 4;

    if ((((int32_t)(cap - last)) >> 4) != 0) {
        if ((((int32_t)(last - pos)) >> 4) == 0) {
            /* pos is the last element: move it one slot up, then fill the hole */
            uint32_t end;
            CALL(SharedRef_CopyArchiveRange, pos, last, pos + 0x10);
            end = FIELD(uint32_t, self, 8);
            CALL(SharedRef_ConstructArchives, end, 1 - (((int32_t)(end - pos)) >> 4), val);
            end = FIELD(uint32_t, self, 8);
            CALL(SharedRef_FillRange, pos, end, val);
        } else {
            /* shift the tail one slot up, then overwrite the slot at pos */
            uint32_t end;
            CALL(SharedRef_CopyArchiveRange, last - 0x10, last, last);
            end = FIELD(uint32_t, self, 8);
            CALL(Vector_AssignRefsBackward, pos, end - 0x10, end);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return (uint32_t)(index * 0x10) + FIELD(uint32_t, self, 4);
    }

    /* no room left: allocate a bigger buffer and move everything over */
    uint32_t growth, size, count, alloc_count, new_first, dst, src;
    int32_t signed_count;
    if (first == 0 || (growth = (uint32_t)(((int32_t)(last - first)) >> 4)) <= 1) {
        growth = 1;
    }
    if (first == 0) {
        size = 0;
    } else {
        size = (uint32_t)(((int32_t)(last - first)) >> 4);
    }
    count = size + growth;
    signed_count = (int32_t)count;
    alloc_count = (signed_count < 0) ? 0 : count;
    new_first = CALL(Mem_Alloc, alloc_count << 4);
    dst = new_first;
    for (src = FIELD(uint32_t, self, 4); src != pos; src += 0x10) {
        CALL(SharedRef_CopyArchive, dst, src);
        dst += 0x10;
    }
    CALL(SharedRef_CopyArchive, dst, val);
    dst += 0x10;
    CALL(SharedRef_CopyArchiveRange, pos, FIELD(uint32_t, self, 8), dst);
    CALL(Vector_DestroyRefs, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 0xc) = (count << 4) + new_first;
    {
        uint32_t moved = CALL(Vector_CountRefs, self);
        FIELD(uint32_t, self, 4) = new_first;
        FIELD(uint32_t, self, 8) = ((moved + 1) << 4) + new_first;
    }
    return (uint32_t)(index * 0x10) + new_first;
}
