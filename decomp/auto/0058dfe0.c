#include "../decomp.h"

/* checks object flags and state; depending on mode byte at 0xa55c8a posts events or validates bit flags */
GAME_FN(0x58dfe0, CDECLCALL, uint16_t, sub_58dfe0_58dfe0, (uint8_t *obj)) {
    uint32_t flags = FIELD(uint16_t, obj, 4);
    if ((flags & 4) == 0 && (flags & 0xe000) == 0x4000) {
        uint32_t u1 = CALL_CDECL(0x583440, (uint32_t)(uintptr_t)obj, 0);
        uint32_t u2 = CALL_CDECL(0x583440, (uint32_t)(uintptr_t)obj, 1);
        uint32_t c = u1 & 0xff;
        uint32_t row = (u1 >> 8) & 0xff;
        uint32_t u2lo = u2 & 0xff;
        uint32_t hi = (u2 >> 8) & 0xff;
        uint32_t mode = GAME_VAR(uint8_t, 0xa55c8a);
        if (mode == 0x7f) {
            uint32_t w0 = FIELD(uint16_t, obj, 0);
            uint32_t s = FIELD(uint8_t, obj, 2) & 1;
            CALL_CDECL(0x5747e0, s, (u2 & 0xffff0000u) | w0, u2, (c << 8) | 0xd);
            if (CALL_CDECL(0x56c460, u2lo, hi) == 0) {
                uint32_t ebx = row;
                uint32_t *tbl = &GAME_VAR(uint32_t, 0xa55d74);
                uint32_t idx = row * 0x24 + (c & 1) * 0x351;
                if (tbl[idx] & 0xfff) {
                    ebx = CALL_CDECL(0x56a030, c);
                }
                if ((int32_t)ebx >= 0) {
                    uint32_t s2 = FIELD(uint8_t, obj, 2) & 1;
                    CALL_CDECL(0x575750, s2, u2, ((ebx & 0xff) << 8) | c);
                }
            }
        } else if (mode == 0x80) {
            if (CALL_CDECL(0x583470, (uint32_t)(uintptr_t)obj, 0, 0) != 0) {
                if (CALL_CDECL(0x583470, (uint32_t)(uintptr_t)obj, 1, 0) != 0) {
                    uint32_t s = FIELD(uint8_t, obj, 2) & 1;
                    if (c != s && u2lo == s) {
                        CALL_CDECL(0x577880, (uint32_t)(uintptr_t)obj, c, row);
                        return 0x7f;
                    }
                }
            }
        }
    }
    return 0;
}
