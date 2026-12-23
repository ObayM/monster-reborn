#include "../decomp.h"

/* card/side event handler: resolves a card slot, posts an event, then triggers a follow-up action */
GAME_FN(0x574f70, CDECLCALL, void, sub_574f70_574f70,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    uint32_t off = (param_1 & 1u) * 0xd44u + param_2 * 0x90u;
    uint8_t *rec = (uint8_t *)0xa55d74u + off;
    uint32_t card = *(uint16_t *)(rec) & 0x0fffu;
    uint32_t arg4Zero = (param_4 == 0u) ? 1u : 0u;
    uint32_t found = 0u;
    uint32_t esi;
    uint32_t w7a;
    uint32_t t;
    uint32_t x;
    uint16_t v;

    if ((CALL_CDECL(0x4025d0, param_4) & 0xffffu) == 0x16u) {
        if (CALL_CDECL(0x56c460, param_1, param_2) != 0u)
            return;
    }
    if (card == 0u)
        return;

    w7a = *(uint16_t *)(rec + 6);
    esi = (((param_2 & 0x1fu) | (param_1 << 15) | 0x1620u) << 16) | card;

    t = ((~(uint32_t)(uint8_t)w7a) & 2u) | (w7a & 1u);
    t = ((t << 4) | (param_2 & 0x0fu)) & 0xffu;
    t = ((t << 1) | (param_1 & 1u)) & 0xffu;

    v = (uint16_t)((t << 8) | (param_1 & 0x80ffu));

    {
        uint32_t d74 = *(uint32_t *)(rec);
        x = (((d74 >> 12) & 1u) + 2u * ((d74 >> 24) & 0x7fu)) & 0xffu;
    }
    v = (uint16_t)(v ^ (uint16_t)(x ^ (v & 0xffu)));

    if ((int32_t)param_2 < 5) {
        if (CALL_CDECL(0x567620, card, 0) != 0u) {
            if (CALL_CDECL(0x57ee80, esi, (uint32_t)(v & 0xffu), 0) != 0u)
                found = 1u;
        }
    }

    {
        uint8_t b = *(uint8_t *)(rec + 6);
        uint32_t p3 = ((uint32_t)(uint8_t)~b >> 1) & 1u;
        uint32_t p4 = (arg4Zero && found) ? 1u : 0u;
        uint32_t p1 = (param_1 != 0u) ? 0x8080u : 0x80u;
        CALL_CDECL(0x5b9170, p1, param_2, p3, p4);
    }

    if ((int32_t)param_2 >= 5)
        return;

    if ((*(uint8_t *)(rec + 6) & 2u) == 0u) {
        if (param_3 == 0u)
            return;
        if (found == 0u)
            return;
        CALL_CDECL(0x5ba490, esi, (uint32_t)(v & 0xffu), (uint32_t)v);
    } else {
        uint32_t b = (uint32_t)GAME_VAR(uint8_t, 0xa577fa) & 1u;
        CALL_CDECL(0x598590, b, 8u, (uint32_t)v);
    }
}
