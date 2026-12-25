#include "../decomp.h"

/* compares two records by field 0x08, falling back to field 0x04 when equal */
typedef struct CmpRec CmpRec;
struct CmpRec {
    uint32_t unknown; /* 0x00 */
    int32_t key1;     /* 0x04 */
    int32_t key2;     /* 0x08 */
};
_Static_assert(offsetof(CmpRec, key1) == 4 && offsetof(CmpRec, key2) == 8, "CmpRec");

GAME_FN(0x49f660, CDECLCALL, int32_t, CmpRec_Compare, (CmpRec *a, CmpRec *b)) {
    int32_t diff = (int32_t)((uint32_t)a->key2 - (uint32_t)b->key2);
    if (diff == 0) {
        diff = (int32_t)((uint32_t)a->key1 - (uint32_t)b->key1);
    }
    return diff;
}
