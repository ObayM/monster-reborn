#include "../decomp.h"

typedef struct __attribute__((packed)) {
    union { uint32_t word[3]; uint8_t byte[12]; struct __attribute__((packed)) { uint16_t extra; uint32_t low, middle; uint16_t top; }; };
    int left;   /* a carry out of the top would count here, like in the original (real numbers never do that) */
} Product;

/* the C library's __ld12mul: a *= b for its 96-bit numbers (80 bits, then 15 of exponent and the sign) */
GAME_FN(0x5cf57f, CDECLCALL, void, ld12mul_5cf57f, (uint8_t *a, const uint8_t *b)) {
    Product p = { { { 0, 0, 0 } } };
    uint16_t sign = (FIELD(uint16_t, a, 10) ^ FIELD(uint16_t, b, 10)) & 0x8000;
    uint16_t ea = FIELD(uint16_t, a, 10) & 0x7fff, eb = FIELD(uint16_t, b, 10) & 0x7fff, exponent = ea + eb;
    if (ea == 0x7fff || eb == 0x7fff || exponent > 0xbffd) goto infinite;
    if (exponent <= 0x3fbf) goto zero;
    if (ea == 0) {
        exponent++;
        if (!(FIELD(uint32_t, a, 8) & 0x7fffffff) && !FIELD(uint32_t, a, 4) && !FIELD(uint32_t, a, 0)) {
            FIELD(uint16_t, a, 10) = 0;
            return;
        }
    }
    if (eb == 0) {
        exponent++;
        if (!(FIELD(uint32_t, b, 8) & 0x7fffffff) && !FIELD(uint32_t, b, 4) && !FIELD(uint32_t, b, 0)) goto zero;
    }

    /* long multiplication, 16 bits at a time, without the parts that are too small to matter */
    for (int i = 0; i < 5; i++) {
        p.left = 5 - i;
        for (int j = 0; p.left; j++, p.left--) {
            uint32_t *sum = (uint32_t *)(p.byte + 2 * i);
            if (CALL(AddOverflow_5ce877, *sum, FIELD(uint16_t, a, 2 * (i + j)) * (uint32_t)FIELD(uint16_t, b, 8 - 2 * j), sum))
                ++*(uint16_t *)(sum + 1);
        }
    }
    exponent += 0xc002;
    while ((int16_t)exponent > 0 && !(p.byte[11] & 0x80)) {
        CALL(UInt96_Shl1, &p);
        exponent--;
    }
    if ((int16_t)exponent <= 0) {
        int lost = 0;
        for (exponent--; (int16_t)exponent < 0; exponent++) {
            lost |= p.byte[0] & 1;
            CALL(ShiftRight96_5ce924, &p);
        }
        p.byte[0] |= lost;
    }

    if ((p.extra > 0x8000 || (p.word[0] & 0x1ffff) == 0x18000) && ++p.low == 0 && ++p.middle == 0 && ++p.top == 0) {
        exponent++;
        p.top = 0x8000;
    }
    if (exponent >= 0x7fff) goto infinite;
    FIELD(uint32_t, a, 0) = p.low;
    FIELD(uint32_t, a, 4) = p.middle;
    FIELD(uint16_t, a, 8) = p.top;
    FIELD(uint16_t, a, 10) = exponent | sign;
    return;

infinite:
    FIELD(uint32_t, a, 0) = 0;
    FIELD(uint32_t, a, 4) = 0;
    FIELD(uint32_t, a, 8) = sign ? 0xffff8000 : 0x7fff8000;
    return;
zero:
    FIELD(uint32_t, a, 0) = 0;
    FIELD(uint32_t, a, 4) = 0;
    FIELD(uint32_t, a, 8) = 0;
}
