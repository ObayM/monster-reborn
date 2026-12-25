#include "../decomp.h"

/* tries a handler from 0x492570 then AllocObject_493400, returning the first that accepts param or NULL */
GAME_FN(0x4924e0, CDECLCALL, uint32_t, sub_4924e0, (uint32_t param)) {
    uint32_t obj = CALL(sub_492570);
    if ((uint8_t)CALL_THIS((*(uint32_t **)obj)[1], obj, param) != 0) {
        return obj;
    }
    if (obj != 0) {
        CALL_THIS((*(uint32_t **)obj)[2], obj, 1);
    }

    obj = CALL(AllocObject_493400);
    if ((uint8_t)CALL_THIS((*(uint32_t **)obj)[1], obj, param) != 0) {
        return obj;
    }
    if (obj != 0) {
        CALL_THIS((*(uint32_t **)obj)[2], obj, 1);
    }
    return 0;
}
