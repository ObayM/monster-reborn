#include "../decomp.h"

/* checks whether a card satisfies some category/predicate based on its fields */
GAME_FN(0x567990, CDECLCALL, uint32_t, Card_CheckPredicate, (uint32_t param)) {
    uint32_t v1;
    uint32_t edi;

    v1 = CALL(Bits_Get20, param) & 0xffff;
    if (v1 >= 0x15) {
        return 0;
    }

    edi = 0;
    if ((CALL(sub_402740, param) & 0xffff) == 1) {
        edi = 1;
    }

    v1 = CALL(Card_GetId, param) & 0xffff;
    if (v1 == 0x4d9 || v1 == 0x2da || v1 == 0x32c || v1 == 0x536 || v1 == 0x5f6) {
        edi = 1;
    }
    return edi;
}
