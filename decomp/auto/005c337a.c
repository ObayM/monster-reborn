#include "../decomp.h"

/* dispatches an object and its two-word context through a per-thread function pointer */
GAME_FN(0x5c337a, CDECLCALL, uint32_t, Exception_CallTranslator,
        (uint32_t *object, uint32_t unused1, uint32_t context, uint32_t unused2, uint32_t unused3,
         uint32_t unused4, uint32_t unused5)) {
    uint32_t ctx[2];
    uint32_t *ptd;
    uint32_t vtable;

    ctx[0] = (uint32_t)object;
    ctx[1] = context;
    vtable = *object;
    ptd = (uint32_t *)CALL(Crt_GetPtd);
    CALL_CDECL(FIELD(uint32_t, ptd, 0x68), vtable, (uint32_t)ctx);
    return 0;
}
