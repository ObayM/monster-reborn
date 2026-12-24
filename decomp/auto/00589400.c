#include "../decomp.h"

/* checks a record flag, resolves a record into the caller's arg slot, and triggers a lookup-guarded side effect */
GAME_FN(0x589400, CDECLCALL, uint32_t, sub_589400, (uint32_t param_1)) {
    uint8_t *base = (uint8_t *)param_1;
    if ((*(uint8_t *)(base + 4) & 4) != 0) {
        return 0;
    }
    uint32_t *outSlot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    if (CALL_CDECL(0x583470, base, 0, outSlot) != 0) {
        uint32_t v = *outSlot;
        uint32_t lo = v & 0xff;
        uint32_t hi = (v >> 8) & 0xff;
        if ((*(uint8_t *)(0xa55d7a + hi * 144 + (v & 1) * 3396) & 1) == 0) {
            CALL_CDECL(0x5751e0, param_1, lo, hi, 0, 0);
        }
    }
    return 0;
}
