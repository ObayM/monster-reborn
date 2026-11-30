#include "../decomp.h"

/* checks whether a card slot can be targeted/used given the field state; returns 1 or 0 */
GAME_FN(0x5b05a0, CDECLCALL, uint32_t, Card_CheckCondition_5b05a0, (uint32_t me, int32_t p2, int32_t p3, int32_t p4)) {
    uint32_t opp = 1 - me;
    uint32_t mside = (me & 1) * 0xd44;
    uint32_t oside = (opp & 1) * 0xd44;
    int big = p3 > 4;
    uint32_t id;
    int32_t v, r;

    id = (uint16_t)CALL_CDECL(0x4022e0, FIELD(uint16_t, 0xa55d74 + mside + p2 * 0x90, 0) & 0xfff);

    if (id > 0x2f9) {
        if (id != 0x540) goto L75c;
        if (big) goto L829;
        {
            uint16_t fl = FIELD(uint16_t, 0xa55d7a + oside + p3 * 0x90, 0);
            if (!(fl & 2)) return 0;
            if (!(fl & 1)) {
                v = (int32_t)CALL_CDECL(0x56f690, opp, p3);
                if (v < 0x76c) return 0;
            } else {
                v = (int32_t)CALL_CDECL(0x56f6b0, opp, p3);
                if (v < 2000) return 0;
            }
        }
        goto L768;
    }

    if (id == 0x2f9 || id == 0x2e8) {
        goto L67f;
    } else if (id == 0x16e) {
        int cond;
        if (CALL_CDECL(0x56bf20, me, p2) == 0) {
            cond = 1;
        } else {
            v = (int32_t)CALL_CDECL(0x56f690, me, p2);
            cond = v < (int32_t)FIELD(uint16_t, 0xa55d64 + oside, 0);
        }
        if (cond && p4 != 0 && FIELD(uint16_t, 0xa55d64 + mside, 0) > 4000) return 0;
        goto L75c;
    } else {
        goto L75c;
    }

L67f:
    if (p4 != 0) {
        int32_t i;
        int flag = 0;
        v = (int32_t)CALL_CDECL(0x56f690, me, p2);
        for (i = 0; i < 5; i++) {
            if ((FIELD(uint32_t, 0xa55d74 + mside + i * 0x90, 0) & 0xfff) != 0) {
                if ((int32_t)CALL_CDECL(0x56f690, me, i) < v) flag = 1;
            }
        }
        if (!flag) return 0;
    }

L75c:
    if (big) goto L829;

L768:
    {
        uint32_t base = oside + p3 * 0x90;
        int16_t sid = (int16_t)CALL_CDECL(0x4022e0, FIELD(uint16_t, 0xa55d74 + base, 0) & 0xfff);
        if (sid == 0x5f2 && (FIELD(uint8_t, 0xa55d7a + base, 0) & 2)) {
            int32_t i;
            uint32_t ptr = 0xa55d7a + oside;
            for (i = 0; i < 5; i++) {
                uint32_t w = FIELD(uint32_t, ptr - 6, 0) & 0xfff;
                if (w != 0) {
                    if (!(FIELD(uint8_t, ptr, 0) & 2)) return 0;
                    if ((int16_t)CALL_CDECL(0x4022e0, w) != 0x5f2) return 0;
                }
                ptr += 0x90;
            }
        }
    }
    if (CALL_CDECL(0x56b5a0, me, p2) == 0) return 1;
    v = (int32_t)CALL_CDECL(0x56f690, me, p2) + 0x3e8;
    r = (int32_t)CALL_CDECL(0x5ade40, opp, p3);
    return v > r ? 1 : 0;

L829:
    v = (int32_t)CALL_CDECL(0x56f690, me, p2);
    if (v >= (int32_t)FIELD(uint16_t, 0xa55d64 + oside, 0)) return 1;
    if (CALL_CDECL(0x56b5a0, me, p2) == 0) return 1;
    v = (int32_t)CALL_CDECL(0x56f690, me, p2);
    if (v < 0x12c) return 0;
    v = (int32_t)CALL_CDECL(0x56f690, me, p2) + 0x3e8;
    r = (int32_t)CALL_CDECL(0x5ade40, opp, (uint32_t)-1);
    return v > r ? 1 : 0;
}
