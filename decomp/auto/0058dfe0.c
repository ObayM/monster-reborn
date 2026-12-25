#include "../decomp.h"

/* checks object flags and state; depending on mode byte at Ask_RunStep posts events or validates bit flags */
GAME_FN(0x58dfe0, CDECLCALL, uint16_t, sub_58dfe0, (uint8_t *obj)) {
    uint32_t flags = FIELD(uint16_t, obj, 4);
    if ((flags & 4) == 0 && (flags & 0xe000) == 0x4000) {
        uint32_t u1 = CALL(Effect_GetTarget, (uint32_t)(uintptr_t)obj, 0);
        uint32_t u2 = CALL(Effect_GetTarget, (uint32_t)(uintptr_t)obj, 1);
        uint32_t c = u1 & 0xff;
        uint32_t row = (u1 >> 8) & 0xff;
        uint32_t u2lo = u2 & 0xff;
        uint32_t hi = (u2 >> 8) & 0xff;
        uint32_t mode = GAME_VAR(uint8_t, Ask_RunStep);
        if (mode == 0x7f) {
            uint32_t w0 = FIELD(uint16_t, obj, 0);
            uint32_t s = FIELD(uint8_t, obj, 2) & 1;
            CALL(Event_AddLink, s, (u2 & 0xffff0000u) | w0, u2, (c << 8) | 0xd);
            if (CALL(Monster_IgnoresSpells, u2lo, hi) == 0) {
                uint32_t ebx = row;
                uint32_t *tbl = &GAME_VAR(uint32_t, Place_Card);
                uint32_t idx = row * 0x24 + (c & 1) * 0x351;
                if (tbl[idx] & 0xfff) {
                    ebx = CALL(Field_FindFreeZone, c);
                }
                if ((int32_t)ebx >= 0) {
                    uint32_t s2 = FIELD(uint8_t, obj, 2) & 1;
                    CALL(Place_MoveTo, s2, u2, ((ebx & 0xff) << 8) | c);
                }
            }
        } else if (mode == 0x80) {
            if (CALL(Effect_TargetIsThere, (uint32_t)(uintptr_t)obj, 0, 0) != 0) {
                if (CALL(Effect_TargetIsThere, (uint32_t)(uintptr_t)obj, 1, 0) != 0) {
                    uint32_t s = FIELD(uint8_t, obj, 2) & 1;
                    if (c != s && u2lo == s) {
                        CALL(Place_DestroyBy, (uint32_t)(uintptr_t)obj, c, row);
                        return 0x7f;
                    }
                }
            }
        }
    }
    return 0;
}
