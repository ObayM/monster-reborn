#include "../decomp.h"

/* one-shot teardown of a global object array: destroys each object, frees the array, resets globals */
GAME_FN(0x54dbe0, CDECLCALL, void, SpareVector_StaticDestruct, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa52ed4);
    if (flag & 1) {
        return;
    }
    uint32_t first = GAME_VAR(uint32_t, 0xa52edc);
    uint32_t last = GAME_VAR(uint32_t, 0xa52ee0);
    GAME_VAR(uint8_t, 0xa52ed4) = flag | 1;
    while (first != last) {
        uint32_t vtbl = *(uint32_t *)first;
        CALL_THIS(*(uint32_t *)vtbl, (void *)first, 0);
        first += 0x10;
    }
    CALL(Mem_Free, GAME_VAR(uint32_t, 0xa52edc));
    GAME_VAR(uint32_t, 0xa52edc) = 0;
    GAME_VAR(uint32_t, 0xa52ee0) = 0;
    GAME_VAR(uint32_t, 0xa52ee4) = 0;
}
