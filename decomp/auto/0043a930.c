#include "../decomp.h"

static int MatchEntry_43a930(uint32_t sw, int32_t field) {
    switch (sw) {
        case 0: return field == 0x2a;
        case 1: return field == 0x2b;
        case 2: return field == 0x2c;
        case 3: return field == 0x2c;
        case 7: return field == 0x2d;
        case 8: return field == 0x2e;
        default: return 0;
    }
}

/* rebuilds the filtered list of card-pack entry indices for the current category and sorts it */
GAME_FN(0x43a930, THISCALL, void, FilterCardPackEntries_43a930, (uint8_t *self)) {
    int32_t field = FIELD(int32_t, self, 0x38);
    if (field < 0x2a || field > 0x2e) return;

    uint32_t mask = CALL(CardPack_GetMaskUpTo);
    uint32_t count = 0;
    for (int32_t i = 1; i < 0x45b; i++) {
        uint32_t v = CALL(CardPack_GetEntry, i);
        if (((v & mask) & 0xFFFF) == 0) continue;
        uint32_t sw = CALL(Card_Frame, i) & 0xFFFF;
        if (MatchEntry_43a930(sw, field)) count++;
    }

    uint32_t begin = FIELD(uint32_t, self, 0x1ac);
    uint32_t end = FIELD(uint32_t, self, 0x1b0);
    uint32_t size;
    if (begin == 0) size = 0;
    else size = (uint32_t)(((int32_t)(end - begin)) >> 2);

    if (size < count) {
        uint32_t n = count - size;
        uint32_t insertVal[2];
        insertVal[0] = 0;
        insertVal[1] = mask;
        end = FIELD(uint32_t, self, 0x1b0);
        CALL(Vector_InsertN_43c2d0, (void *)(self + 0x1a8), end, n, (uint32_t)insertVal);
    } else {
        if (begin != 0) {
            uint32_t size2 = (uint32_t)(((int32_t)(end - begin)) >> 2);
            if (count < size2) {
                uint32_t dest = begin + count * 4;
                uint32_t src = FIELD(uint32_t, self, 0x1b0);
                CALL(Vec_CopyDownSetEnd, (void *)(self + 0x1a8), dest, src);
            }
        }
    }

    uint32_t inserted = 0;
    uint32_t offset = 0;
    for (int32_t i = 1; i < 0x45b; i++) {
        uint32_t v = CALL(CardPack_GetEntry, i);
        if (((v & mask) & 0xFFFF) == 0) continue;
        uint32_t sw = CALL(Card_Frame, i) & 0xFFFF;
        if (MatchEntry_43a930(sw, field)) {
            uint32_t b = FIELD(uint32_t, self, 0x1ac);
            *(uint32_t *)(b + offset) = (uint32_t)i;
            inserted++;
            offset += 4;
        }
    }

    uint32_t base = FIELD(uint32_t, self, 0x1ac);
    CALL(Qsort_5c3ee9, base, inserted, 4, AT_CompareFirstWords_47dcb0);
}
