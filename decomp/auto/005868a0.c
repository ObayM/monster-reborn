#include "../decomp.h"

/* Handles a duel/card effect mode dispatch and returns a status code. */
GAME_FN(0x5868a0, CDECLCALL, uint32_t, sub_5868a0, (uint8_t *param_1)) {
    uint32_t uVar2;
    uint32_t uVar8;
    uint32_t uVar6;
    uint32_t uVar3;
    uint32_t idx;
    uint32_t uVar9;
    uint8_t mode;

    if (FIELD(uint8_t, param_1, 4) & 4)
        return 0;

    uVar2 = CALL_CDECL(0x583440, param_1, 0);
    uVar8 = uVar2 & 0xffu;
    uVar6 = (uVar2 >> 8) & 0xffu;
    uVar3 = uVar2 & 1u;
    idx = uVar6 * 0x90u + uVar3 * 0xd44u;

    mode = GAME_VAR(uint8_t, 0xa55c8a);
    uVar9 = (uint32_t)FIELD(uint16_t, (uint8_t *)0xa55d74, idx) & 0xfffu;

    if (mode == 0x7eu) {
        uint32_t v = CALL_CDECL(0x56f6b0, uVar8, uVar6);
        if ((int32_t)v > 2000) {
            CALL_CDECL(0x574f40, param_1, uVar8, uVar6, 0);
        } else {
            CALL_CDECL(0x577880, param_1, uVar8, uVar6);
        }
        return 1;
    }

    if (mode == 0x7fu) {
        uint32_t evt;
        CALL_CDECL(0x578430, uVar8, uVar9);
        evt = (uVar8 != 0) ? 0x80f1u : 0x00f1u;
        CALL_CDECL(0x5b9170, evt, 0xf, 0, 0);
        CALL_CDECL(0x59ca20, 0xffffffffu);
        return 0x7eu;
    }

    if (mode == 0x80u) {
        uint32_t id;
        uint16_t condw;
        uint32_t dw;
        uint32_t b6;
        uint32_t i4;
        uint32_t flagBits;
        uint32_t v;
        uint32_t flags;
        uint8_t pkt[0x14];

        if (CALL_CDECL(0x583470, param_1, 0, 0) == 0)
            return 0;

        condw = FIELD(uint16_t, (uint8_t *)0xa55d74, idx + 6);
        if ((condw & 1u) == 0 || (condw & 2u) != 0)
            return 0;

        id = CALL_CDECL(0x4022e0, uVar9) & 0xffffu;
        if (id != 0x1cdu && id != 0x45cu) {
            CALL_CDECL(0x574f40, param_1, uVar8, uVar6, 1);
            return 0x7fu;
        }

        CALL_CDECL(0x574f40, param_1, uVar8, uVar6, 0);

        dw = FIELD(uint32_t, (uint8_t *)0xa55d74, idx);
        b6 = (uint32_t)FIELD(uint8_t, (uint8_t *)0xa55d74, idx + 6);
        i4 = ((dw >> 12) & 1u) + (((dw >> 24) & 0x7fu) * 2u);
        flagBits = b6 & 3u;
        v = (((flagBits << 4) | (uVar6 & 0xfu)) << 1) | (uVar8 & 1u);
        flags = (uVar8 & 1u) | ((uVar6 & 0x1fu) << 1);

        FIELD(uint16_t, pkt, 0x00) = (uint16_t)uVar9;
        FIELD(uint32_t, pkt, 0x06) = 0;
        FIELD(uint32_t, pkt, 0x0a) = 0;
        FIELD(uint32_t, pkt, 0x0e) = 0;
        FIELD(uint32_t, pkt, 0x02) = 0;
        FIELD(uint16_t, pkt, 0x12) = 0;

        FIELD(uint16_t, pkt, 0x02) = (uint16_t)flags;
        FIELD(uint16_t, pkt, 0x04) = (uint16_t)((i4 << 5) & 0x1fe0u);
        FIELD(uint16_t, pkt, 0x02) = (uint16_t)((FIELD(uint16_t, pkt, 0x02) & 0xdfffu) | 0x1000u);
        FIELD(uint16_t, pkt, 0x10) = (uint16_t)i4;
        FIELD(uint16_t, pkt, 0x12) = (uint16_t)v;

        CALL_CDECL(0x578390, uVar8, uVar9, uVar6);
        CALL_CDECL(0x59de30, pkt, 0);
        CALL_CDECL(0x59de70, pkt, 0);
        CALL_CDECL(0x59deb0, pkt, 0);
        return 0x7fu;
    }

    return 0;
}
