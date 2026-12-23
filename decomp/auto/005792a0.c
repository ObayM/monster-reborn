#include "../decomp.h"

/* posts a sequence of events for slots derived from a random/time-based count */
GAME_FN(0x5792a0, CDECLCALL, void, sub_5792a0, (uint32_t param_1)) {
    int32_t first = (int32_t)CALL_CDECL(0x40cae0);
    int32_t count;
    if (first > 5) {
        count = 5;
    } else {
        count = (int32_t)CALL_CDECL(0x40cae0);
    }
    int32_t last = (int32_t)((uint32_t)count - 1);
    if (last < 0) {
        return;
    }
    uint32_t id = ((param_1 != 0) ? 0x8000u : 0u) | 0x6c;
    int32_t esi = (int32_t)((uint32_t)last + 1);
    int32_t ebx = esi;
    do {
        uint32_t v1 = *(uint32_t *)CALL_CDECL(0x40cd00, (uint32_t)esi);
        uint32_t hi = (v1 >> 24) & 0x7f;
        uint32_t v2 = *(uint32_t *)CALL_CDECL(0x40cd00, (uint32_t)esi);
        uint32_t arg3 = ((v2 >> 12) & 1) + hi * 2;
        CALL_CDECL(0x5b9170, id, 0xd, arg3, 0);
        esi--;
        ebx--;
    } while (ebx != 0);
}
