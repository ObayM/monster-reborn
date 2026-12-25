#include "../decomp.h"

GAME_FN(0x565050, CDECLCALL, uint32_t, Thread_Main, (void *obj)) {
    void **vtbl = *(void ***)obj;
    CALL_THIS(vtbl[9], obj);
    vtbl = *(void ***)obj;
    CALL_THIS(vtbl[0], obj);
    vtbl = *(void ***)obj;
    return CALL_THIS(vtbl[10], obj);
}
