#include "../decomp.h"

/* one-shot teardown of a global object array: destroys each object, frees the array, resets globals */
GAME_FN(0x54dbe0, CDECLCALL, void, GlobalArray_Destroy_54dbe0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa52ed4);
    uint32_t esi;
    uint32_t edi;

    if ((flag & 1) != 0) {
        return;
    }
    esi = GAME_VAR(uint32_t, 0xa52edc);
    edi = GAME_VAR(uint32_t, 0xa52ee0);
    GAME_VAR(uint8_t, 0xa52ed4) = (uint8_t)(flag | 1);
    while (esi != edi) {
        uint32_t vtbl = *(uint32_t *)esi;
        CALL_THIS(*(uint32_t *)vtbl, (void *)esi, 0);
        esi += 0x10;
    }
    CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa52edc));
    GAME_VAR(uint32_t, 0xa52edc) = 0;
    GAME_VAR(uint32_t, 0xa52ee0) = 0;
    GAME_VAR(uint32_t, 0xa52ee4) = 0;
}
