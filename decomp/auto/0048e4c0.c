#include "../decomp.h"

static void ReleaseData_48e4c0(uint32_t p) {
    if (p != 0) {
        uint8_t *q = (uint8_t *)(uintptr_t)(p - 1);
        uint8_t c = *q;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)(uintptr_t)q);
        } else {
            *q = (uint8_t)(c - 1);
        }
    }
}

/* lexicographic compare of the two fetched strings: returns true if a's string is less than b's */
GAME_FN(0x48e4c0, CDECLCALL, uint8_t, StringLess_48e4c0, (void *a, void *b)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t r1 = CALL(CopyTruncatedString_48e5d0, FIELD(uint32_t, b, 4), (uint32_t)(uintptr_t)(frame + 0x1c));
    uint32_t r2 = CALL(CopyTruncatedString_48e5d0, FIELD(uint32_t, a, 4), (uint32_t)(uintptr_t)(frame + 0x0c));

    uint32_t len1 = FIELD(uint32_t, (void *)(uintptr_t)r1, 8);
    uint32_t data1 = FIELD(uint32_t, (void *)(uintptr_t)r1, 4);
    if (data1 == 0) data1 = ADDR(String_Empty);
    uint32_t len2 = FIELD(uint32_t, (void *)(uintptr_t)r2, 8);
    uint32_t data2 = FIELD(uint32_t, (void *)(uintptr_t)r2, 4);

    uint32_t minlen = (len2 < len1) ? len2 : len1;
    int32_t cmp;
    uint32_t i = 0;
    uint8_t equal = 1;
    for (; i < minlen; i++) {
        uint8_t x = ((const uint8_t *)(uintptr_t)data2)[i];
        uint8_t y = ((const uint8_t *)(uintptr_t)data1)[i];
        if (x != y) {
            cmp = (x < y) ? -1 : 1;
            equal = 0;
            break;
        }
    }
    if (equal) {
        if (len2 < len1) cmp = -1;
        else cmp = (len2 != len1) ? 1 : 0;
    }
    uint8_t bl = (cmp < 0) ? 1 : 0;

    uint32_t d2 = FIELD(uint32_t, frame, 0x10);
    ReleaseData_48e4c0(d2);

    uint32_t d1 = FIELD(uint32_t, frame, 0x20);
    FIELD(uint32_t, frame, 0x10) = 0;
    FIELD(uint32_t, frame, 0x14) = 0;
    FIELD(uint32_t, frame, 0x18) = 0;
    ReleaseData_48e4c0(d1);

    return bl;
}
