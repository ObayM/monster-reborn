#include "../decomp.h"

/* vector<16-byte element>::insert(pos, const elem *val): returns pointer to inserted element */
GAME_FN(0x544190, THISCALL, uint32_t, Vector_InsertArchive, (uint8_t *self, uint32_t pos, uint32_t val)) {
    uint32_t begin = FIELD(uint32_t, self, 4);
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t cap = FIELD(uint32_t, self, 0xc);
    int32_t idx = ((int32_t)(pos - begin)) >> 4;

    if ((((int32_t)(cap - end)) >> 4) != 0) {
        if ((((int32_t)(end - pos)) >> 4) == 0) {
            uint32_t e;
            CALL(SharedRef_CopyArchiveRange, pos, end, pos + 0x10);
            e = FIELD(uint32_t, self, 8);
            CALL(SharedRef_ConstructArchives, e, 1 - (((int32_t)(e - pos)) >> 4), val);
            e = FIELD(uint32_t, self, 8);
            CALL(SharedRef_FillRange, pos, e, val);
        } else {
            CALL(SharedRef_CopyArchiveRange, end - 0x10, end, end);
            end = FIELD(uint32_t, self, 8);
            CALL(Vector_AssignRefsBackward, pos, end - 0x10, end);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return (uint32_t)(idx * 0x10) + FIELD(uint32_t, self, 4);
    }

    {
        uint32_t grow, size, count, alloc, nb, dst, p;
        int32_t cnt;
        if (begin == 0 || (grow = (uint32_t)(((int32_t)(end - begin)) >> 4)) <= 1) {
            grow = 1;
        }
        if (begin == 0) {
            size = 0;
        } else {
            size = (uint32_t)(((int32_t)(end - begin)) >> 4);
        }
        count = size + grow;
        cnt = (int32_t)count;
        alloc = (cnt < 0) ? 0 : count;
        nb = CALL(Mem_Alloc, alloc << 4);
        dst = nb;
        for (p = FIELD(uint32_t, self, 4); p != pos; p += 0x10) {
            CALL(SharedRef_CopyArchive, dst, p);
            dst += 0x10;
        }
        CALL(SharedRef_CopyArchive, dst, val);
        dst += 0x10;
        CALL(SharedRef_CopyArchiveRange, pos, FIELD(uint32_t, self, 8), dst);
        CALL(Vector_DestroyRefs, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        FIELD(uint32_t, self, 0xc) = (count << 4) + nb;
        {
            uint32_t r = CALL(Vector_CountRefs, self);
            FIELD(uint32_t, self, 4) = nb;
            FIELD(uint32_t, self, 8) = ((r + 1) << 4) + nb;
        }
        return (uint32_t)(idx * 0x10) + nb;
    }
}
