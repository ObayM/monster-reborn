#include "../decomp.h"

/* validates a descriptor against global tables, then posts a sequence of phase events */
GAME_FN(0x58c2e0, CDECLCALL, uint32_t, sub_58c2e0, (uint8_t *p)) {
    uint32_t w, bit, inv, val;
    uint32_t qb, rnd, tmp, edi, r1, p1, card, r3;

    if ((p[4] & 4) != 0)
        return 0;

    w = FIELD(uint16_t, p, 2);
    bit = w & 1;
    val = *(const uint32_t *)(uintptr_t)(0xa55d74u + 144u * ((w >> 1) & 0x1f) + 3396u * bit) & 0xfff;
    if ((uint16_t)val != FIELD(uint16_t, p, 0))
        return 0;
    if ((w & 0x3000) != 0x1000)
        return 0;

    inv = 1 - bit;
    qb = *(const uint16_t *)(uintptr_t)(0xa55d68u + 3396u * inv);
    if ((qb & 0xff) == 0)
        return 0;
    qb &= 0xff;

    rnd = CALL_CDECL(0x5bddb0, qb);
    tmp = CALL_CDECL(0x570230, inv, 0xb, rnd);
    edi = tmp & 0xffff;

    r1 = CALL_CDECL(0x5b9170, bit == 0 ? 0x8021u : 0x21u, 0, 0, 0);
    p1 = (((r1 & 0xffff0000u) | w) << 15) | 8u;
    CALL_CDECL(0x5b9170, p1, inv, ((rnd & 0xffu) << 8) | 0xbu, 0);

    CALL_CDECL(0x578430, inv, edi);
    card = CALL_CDECL(0x4022e0, edi, rnd, 0);

    r3 = CALL_CDECL(0x5b9170, bit == 0 ? 0x801fu : 0x1fu, card, rnd, 0);
    return r3 & 0xffff0000u;
}
