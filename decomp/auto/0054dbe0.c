#include "../decomp.h"

/* one-shot teardown of a global object array: destroys each object, frees the array, resets globals */
GAME_FN(0x54dbe0, CDECLCALL, void, SpareVector_StaticDestruct, (void)) {
    uint8_t flag = SpareVector_Ready;
    if (flag & 1) {
        return;
    }
    uint32_t first = SpareVector_Begin;
    uint32_t last = SpareVector_End;
    SpareVector_Ready = flag | 1;
    while (first != last) {
        uint32_t vtbl = *(uint32_t *)first;
        CALL_THIS(*(uint32_t *)vtbl, (void *)first, 0);
        first += 0x10;
    }
    CALL(Mem_Free, SpareVector_Begin);
    SpareVector_Begin = 0;
    SpareVector_End = 0;
    SpareVector_CapEnd = 0;
}
