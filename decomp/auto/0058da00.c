#include "../decomp.h"

/* conditionally calls 0x5751e0 when the object and table entry satisfy the flags */
GAME_FN(0x58da00, CDECLCALL, uint32_t, sub_58da00, (uint8_t *p)) {
    uint32_t result = 0;

    if ((FIELD(uint8_t, p, 4) & 4) == 0) {
        if (CALL_CDECL(0x583470, p, 0, 0) != 0) {
            uint32_t v = CALL_CDECL(0x583440, p, 0);
            uint32_t low = v & 0xff;
            uint32_t high = (v >> 8) & 0xff;
            uint16_t entry = GAME_VAR(uint16_t, 0x00a55d7a + (low & 1) * 0xd44 + high * 0x90);

            if ((entry & 1) != 0 && (entry & 2) == 0) {
                result = CALL_CDECL(0x5751e0, p, low, high, 1, 0) & 0xffff0000u;
            }
        }
    }
    return result;
}
