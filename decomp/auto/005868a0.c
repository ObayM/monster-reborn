#include "../decomp.h"

/* Handles a duel/card effect mode dispatch and returns a status code. */
GAME_FN(0x5868a0, CDECLCALL, uint16_t, sub_5868a0, (uint8_t *param_1)) {
    uint32_t uVar2;
    uint32_t uVar8;
    uint32_t uVar6;
    uint32_t uVar3;
    uint32_t idx;
    uint32_t uVar9;
    uint8_t mode;

    if (FIELD(uint8_t, param_1, 4) & 4)
        return 0;

    uVar2 = CALL(Effect_GetTarget, param_1, 0);
    uVar8 = uVar2 & 0xffu;
    uVar6 = (uVar2 >> 8) & 0xffu;
    uVar3 = uVar2 & 1u;
    idx = uVar6 * 0x90u + uVar3 * 0xd44u;

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    uVar9 = (uint32_t)FIELD(uint16_t, (uint8_t *)Place_Card, idx) & 0xfffu;

    if (mode == 0x7eu) {
        uint32_t v = CALL(Monster_Defense, uVar8, uVar6);
        if ((int32_t)v > 2000) {
            CALL(Place_TurnOverBy, param_1, uVar8, uVar6, 0);
        } else {
            CALL(Place_DestroyBy, param_1, uVar8, uVar6);
        }
        return 1;
    }

    if (mode == 0x7fu) {
        uint32_t evt;
        CALL(Event_ShowFlip, uVar8, uVar9);
        evt = (uVar8 != 0) ? 0x80f1u : 0x00f1u;
        CALL(Event_Post, evt, 0xf, 0, 0);
        CALL(Field_RunCastleOfDarkIllusions, 0xffffffffu);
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

        if (CALL(sub_583470, param_1, 0, 0) == 0)
            return 0;

        condw = FIELD(uint16_t, (uint8_t *)Place_Card, idx + 6);
        if ((condw & 1u) == 0 || (condw & 2u) != 0)
            return 0;

        id = CALL(Card_Kind, uVar9) & 0xffffu;
        if (id != 0x1cdu && id != 0x45cu) {
            CALL(Place_TurnOverBy, param_1, uVar8, uVar6, 1);
            return 0x7fu;
        }

        CALL(Place_TurnOverBy, param_1, uVar8, uVar6, 0);

        dw = FIELD(uint32_t, (uint8_t *)Place_Card, idx);
        b6 = (uint32_t)FIELD(uint8_t, (uint8_t *)Place_Card, idx + 6);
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

        CALL(Event_ShowEffect, uVar8, uVar9, uVar6);
        CALL(Effect_AskCost, pkt, 0);
        CALL(Effect_AskTarget, pkt, 0);
        CALL(Effect_Run, pkt, 0);
        return 0x7fu;
    }

    return 0;
}
