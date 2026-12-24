#include "../decomp.h"

/* validates a slot/table entry and triggers an action through 0x574810 */
GAME_FN(0x588ae0, CDECLCALL, uint32_t, sub_588ae0, (uint8_t *arg)) {
    uint8_t *slot;
    uint32_t ebx, ecx, idx, bit, word, res;

    if (FIELD(uint8_t, arg, 4) & 4) {
        return 0;
    }
    slot = (uint8_t *)guest_frame() + 8;
    if (CALL_CDECL(0x583470, arg, 0, slot) == 0) {
        return 0;
    }
    ebx = FIELD(uint32_t, slot, 0);
    ecx = (ebx >> 8) & 0xff;
    idx = ecx * 0x90 + (ebx & 1) * 0xd44;
    if ((FIELD(uint8_t, (void *)0xa55d7a, idx) & 2) == 0) {
        return 0;
    }
    if ((FIELD(uint32_t, (void *)0xa55d74, idx) & 0xfff) == 0) {
        return 0;
    }
    bit = FIELD(uint8_t, arg, 2) & 1;
    word = FIELD(uint16_t, arg, 0);
    res = CALL_CDECL(0x574810, bit, word, ebx, 0xc);
    return res & 0xffff0000u;
}
