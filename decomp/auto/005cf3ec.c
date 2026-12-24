#include "../decomp.h"

/* Converts each wide string in the NULL-terminated pointer list at *0xa539b8 to multibyte and
   passes it to 0x5cfac3; returns 0 when the list ends, -1 on any failure. */
GAME_FN(0x5cf3ec, CDECLCALL, uint32_t, ConvWideListToMb_5cf3ec, (void)) {
    uint32_t *pList = (uint32_t *)GAME_VAR(uint32_t, 0xa539b8);
    uint32_t wstr = pList[0];
    if (wstr == 0) {
        return 0;
    }
    for (;;) {
        uint32_t n = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), 1u, 0u, wstr, 0xffffffffu, 0u, 0u, 0u, 0u);
        if (n == 0) {
            return 0xffffffffu;
        }
        uint32_t buf = CALL_CDECL(0x5c5b32, n);
        if (buf == 0) {
            return 0xffffffffu;
        }
        uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), 1u, 0u, pList[0], 0xffffffffu, buf, n, 0u, 0u);
        if (r == 0) {
            return 0xffffffffu;
        }
        CALL_CDECL(0x5cfac3, buf, 0u);
        uint32_t next = pList[1];
        pList++;
        if (next == 0) {
            break;
        }
        wstr = next;
    }
    return 0;
}
