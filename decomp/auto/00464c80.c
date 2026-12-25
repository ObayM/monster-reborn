#include "../decomp.h"

/* adds param_4 to the count of the entry with the given key in the per-type list, creating the entry if missing; returns the new count (0 for the type-3 fast path) */
GAME_FN(0x464c80, THISCALL, uint32_t, DeckTable_AddToList, (uint32_t self, int32_t type, int32_t key, int32_t amount)) {
    int32_t i, n;
    uint32_t begin, vec, obj;
    uint32_t local[4];

    if (type == 3) {
        i = 0;
        for (;;) {
            begin = FIELD(uint32_t, self, 0xa4);
            if (begin == 0) n = 0;
            else n = ((int32_t)(FIELD(uint32_t, self, 0xa8) - begin)) >> 4;
            if (i >= n) break;
            obj = FIELD(uint32_t, FIELD(uint32_t, self, 0xa4) + i * 16, 4);
            if (FIELD(int32_t, obj, 0) == key) {
                obj = FIELD(uint32_t, FIELD(uint32_t, self, 0xa4) + i * 16, 4);
                FIELD(int32_t, obj, 4) = FIELD(int32_t, obj, 4) + amount;
                return 0;
            }
            i++;
        }
    }

    vec = self + (type + 0xb) * 0x10;
    i = 0;
    for (;;) {
        begin = FIELD(uint32_t, vec, 4);
        if (begin == 0) n = 0;
        else n = ((int32_t)(FIELD(uint32_t, vec, 8) - begin)) >> 4;
        if (i >= n) break;
        obj = FIELD(uint32_t, FIELD(uint32_t, self, 0xb4 + type * 0x10) + i * 16, 4);
        if (FIELD(int32_t, obj, 0) == key) break;
        i++;
    }

    begin = FIELD(uint32_t, vec, 4);
    if (begin == 0) n = 0;
    else n = ((int32_t)(FIELD(uint32_t, vec, 8) - begin)) >> 4;

    if (i == n) {
        uint32_t p = CALL(Mem_Alloc, 0xc);
        if (p != 0) {
            FIELD(uint32_t, p, 4) = 1;
            FIELD(int32_t, p, 0) = key;
            FIELD(int32_t, p, 8) = -1;
        }
        local[1] = 0;
        local[0] = ADDR(SharedRef_ArrayVtable);
        local[3] = 0;
        local[2] = 0;
        CALL(SharedRef_Set, (uint32_t)&local[0], p);
        CALL(Vector_InsertArrayRef, vec, FIELD(uint32_t, vec, 8), (uint32_t)&local[0]);
        CALL(SharedRef_DestructArray, (uint32_t)&local[0]);
    } else {
        obj = FIELD(uint32_t, FIELD(uint32_t, self, 0xb4 + type * 0x10) + i * 16, 4);
        FIELD(int32_t, obj, 4) = FIELD(int32_t, obj, 4) + amount;
    }
    obj = FIELD(uint32_t, FIELD(uint32_t, self, 0xb4 + type * 0x10) + i * 16, 4);
    return FIELD(uint32_t, obj, 4);
}
