#include "../decomp.h"

/* checks a card's status after refreshing it and, on failure, records an error and pauses */
GAME_FN(0x575a10, CDECLCALL, void, sub_575a10_575a10, (uint32_t param_1, int32_t param_2)) {
    uint32_t *puVar1;
    uint32_t v;
    uint32_t idx;
    uint32_t r;
    uint32_t id;

    if (param_2 < 0) return;

    puVar1 = (uint32_t *)CALL_CDECL(0x5700f0, param_1, 0xb, (uint32_t)param_2);
    CALL_CDECL(0x5759a0, param_1, (uint32_t)param_2, (uint32_t)puVar1, 0);

    v = *puVar1;
    idx = ((v >> 0xc) & 1) + ((v >> 0x18) & 0x7f) * 2;

    r = CALL_CDECL(0x570c70, param_1, idx);
    if (r != 0) {
        id = CALL_CDECL(0x402460, 0x443);
        CALL_CDECL(0x578400, param_1, id);
        CALL_CDECL(0x5784e0, param_1, 2000);
    }
}
