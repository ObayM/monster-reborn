#include "../decomp.h"

/* iterates matching range records and invokes the handler for entries whose flag is clear */
typedef struct RangeRecord {
    int32_t lo;       /* 0x00 */
    int32_t hi;       /* 0x04 */
    uint32_t field_08;/* 0x08 */
    uint32_t index;   /* 0x0c */
    uint32_t base;    /* 0x10 */
} RangeRecord;
_Static_assert(offsetof(RangeRecord, lo) == 0x00 &&
               offsetof(RangeRecord, hi) == 0x04 &&
               offsetof(RangeRecord, field_08) == 0x08 &&
               offsetof(RangeRecord, index) == 0x0c &&
               offsetof(RangeRecord, base) == 0x10 &&
               sizeof(RangeRecord) == 0x14, "RangeRecord");

GAME_FN(0x5c6732, CDECLCALL, uint32_t, Exception_FindCatchForOsError, (uint32_t p1, uint32_t p2, uint32_t p3,
                                                   uint32_t p4, uint32_t p5, int32_t p6,
                                                   uint32_t p7, uint32_t p8)) {
    uint8_t *ptd = (uint8_t *)CALL(Crt_GetPtd);
    uint32_t start, end;
    RangeRecord *rec;

    if (*(uint32_t *)(ptd + 0x68) != 0) {
        uint32_t r = CALL(Exception_CallTranslator, p1, p2, p3, p4, p5, p7, p8);
        if (r != 0) {
            return r;
        }
    }

    rec = (RangeRecord *)CALL(Exception_GetTryRange, p5, p7, (uint32_t)p6, &start, &end);
    while (start < end) {
        if (rec->lo <= p6 && p6 <= rec->hi) {
            uint32_t computed = (rec->index << 4) + rec->base;
            uint32_t checked = *(uint32_t *)(computed - 0xc);
            if (checked == 0 || *(uint8_t *)(checked + 8) == 0) {
                CALL(Exception_CatchException, 
                    p1, p2, p3, p4, p5, computed - 0x10, 0, (uint32_t)rec, p7, p8, 1);
            }
        }
        start++;
        rec++;
    }
    return start;
}
