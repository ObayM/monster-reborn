#include "../decomp.h"

static uint16_t Transform_40d550(uint16_t *p4, uint16_t src)
{
    uint32_t s = (uint32_t)src;
    uint16_t v = *p4;

    v = (uint16_t)((((uint32_t)v ^ s) & 0x7fffu) ^ s);
    *p4 = v;

    v = (uint16_t)((uint32_t)v ^ ((((uint32_t)(uint8_t)s ^ (uint32_t)(uint8_t)v) & 1u)));
    *p4 = v;

    v = (uint16_t)((uint32_t)v ^ ((((uint32_t)v ^ s) & 0x4000u)));
    *p4 = v;

    v = (uint16_t)((uint32_t)v ^ ((((uint32_t)v ^ s) & 0x3fc0u)));
    *p4 = v;

    return (uint16_t)(((((uint32_t)(uint8_t)s ^ (uint32_t)(uint8_t)v) & 0x3eu) ^ (uint32_t)v));
}

/* updates packed state and dispatches one of several bitfield handlers */
GAME_FN(0x40d550, CDECLCALL, uint32_t, sub_40d550, (void))
{
    uint32_t g6a = GAME_VAR(uint32_t, 0xa5506a);
    uint32_t esi = GAME_VAR(uint32_t, 0xa5506c);
    uint32_t edi = GAME_VAR(uint32_t, 0x5f300c);

    uint16_t *slot12 = (uint16_t *)((uint8_t *)guest_frame() + 0x12);
    uint16_t *slot14 = (uint16_t *)((uint8_t *)guest_frame() + 0x14);

    if ((uint8_t)(g6a >> 8) != 0) {
        uint32_t r = CALL_THIS(0x41d0c0, edi);
        if ((uint8_t)r == 0) {
            GAME_VAR(uint16_t, 0xa5506a) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa5506a) & 0xfffeu);
        }
        return r;
    }

    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)((g6a & 0xffu) ^ 0x100u);

    uint32_t v70 = GAME_VAR(uint32_t, 0xa55070);
    uint16_t s = (uint16_t)v70;
    uint32_t field = ((uint32_t)s >> 1) & 0x1fu;

    if (field >= 0xcu && field <= 0xfu) {
        uint16_t l6 = Transform_40d550(slot14, s);
        *slot12 = l6;
        CALL_THIS(0x41d160, edi, esi, slot12);
    }
    else {
        uint32_t a0 = (uint32_t)s & 1u;
        uint32_t kind = ((uint32_t)s >> 1) & 0x1fu;
        uint32_t idx = ((uint32_t)s >> 6) & 0xffu;

        uint32_t r1 = CALL_CDECL(0x41cee0, a0, kind, idx);
        if (r1 == 0) {
            GAME_VAR(uint16_t, 0xa5506a) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa5506a) & 0xfffeu);
            return 0;
        }

        uint32_t v70b = GAME_VAR(uint32_t, 0xa55070);
        uint16_t sb = (uint16_t)v70b;
        uint32_t a0b = (uint32_t)sb & 1u;
        uint32_t kindb = ((uint32_t)sb >> 1) & 0x1fu;
        uint32_t idxb = ((uint32_t)sb >> 6) & 0xffu;

        uint32_t r2 = CALL_CDECL(0x41cee0, a0b, kindb, idxb);
        esi = FIELD(uint32_t, (void *)r2, 0x10);
    }

    uint16_t id1 = (uint16_t)CALL_CDECL(0x4022e0, esi);
    if (id1 >= 0x780u) {
        uint16_t id2 = (uint16_t)CALL_CDECL(0x4022e0, esi);
        if (id2 <= 0x783u) {
            uint8_t hb = GAME_VAR(uint8_t, 0xa55072);
            uint32_t fieldh = ((uint32_t)hb >> 1) & 0x1fu;
            if (fieldh >= 0xcu && fieldh <= 0xfu) {
                uint32_t v70c = GAME_VAR(uint32_t, 0xa55070);
                uint16_t sc = (uint16_t)v70c;
                uint16_t l6 = Transform_40d550(slot14, sc);
                *slot12 = l6;
                return CALL_THIS(0x41d3f0, edi, slot12);
            }
        }
    }

    uint16_t h = GAME_VAR(uint16_t, 0xa55072);
    {
        uint16_t l6 = Transform_40d550(slot14, h);
        *slot12 = l6;
    }

    uint16_t s2 = (uint16_t)GAME_VAR(uint32_t, 0xa55070);
    {
        uint16_t l6b = Transform_40d550(slot14, s2);
        *slot14 = l6b;
    }

    return CALL_THIS(0x41df00, edi, slot14, slot12);
}
