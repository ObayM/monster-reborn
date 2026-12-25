#include "../decomp.h"

/* builds and optionally registers an object, forwarding initialization to several helpers */
GAME_FN(0x5c68ed, CDECLCALL, void, Exception_CatchException,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t *p8, uint32_t p9, uint32_t p10)) {
    uint32_t result;

    if (p7 != 0) {
        CALL(Exception_BuildCatchObject, p1, p2, p6, p7);
    }

    CALL_STD(0x5c327c, p10 == 0 ? p2 : p10, p1);

    CALL(Exception_UnwindToState, p2, p4, p5, *p8);
    FIELD(uint32_t, (void *)p2, 8) = p8[1] + 1;

    result = CALL(Exception_CallCatchBlock, p1, p2, p3, p5,
                        FIELD(uint32_t, (void *)p6, 0xc), p9, 0x100);
    if (result != 0) {
        CALL_CDECL(0x5c323a, result, p2);
    }
}
