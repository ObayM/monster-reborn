#include "../decomp.h"

/* dispatches an object and its two-word context through a per-thread function pointer */
GAME_FN(0x5c337a, CDECLCALL, uint32_t, Exception_CallTranslator, (uint32_t *p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t ctx[2];
    uint32_t *ptd;
    uint32_t arg0;

    ctx[0] = (uint32_t)p1;
    ctx[1] = p3;
    arg0 = *p1;
    ptd = (uint32_t *)CALL(Crt_GetPtd);
    CALL_CDECL(FIELD(uint32_t, ptd, 0x68), arg0, (uint32_t)ctx);
    return 0;
}
