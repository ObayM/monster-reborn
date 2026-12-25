#include "../decomp.h"

GAME_FN(0x565050, CDECLCALL, uint32_t, Thread_Main, (void *obj)) {
    CALL_THIS((*(uint32_t **)obj)[9], obj);
    CALL_THIS((*(uint32_t **)obj)[0], obj);
    return CALL_THIS((*(uint32_t **)obj)[10], obj);
}
