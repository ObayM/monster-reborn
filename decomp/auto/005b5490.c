#include "../decomp.h"

/* Queries two id lookups for the struct and tests the resulting values against table thresholds */
GAME_FN(0x5b5490, CDECLCALL, uint32_t, sub_5b5490_5b5490, (uint8_t *p))
{
    uint32_t esi;

    uint8_t byte0 = *((volatile uint8_t *)p + 2);
    uint16_t word0 = *(volatile uint16_t *)p;
    uint32_t bit0 = byte0 & 1;

    esi = 0;
    int32_t r = (int32_t)CALL_CDECL(0x5af5a0, (uint32_t)(1 - bit0), (uint32_t)word0, 0);
    if (r >= 0) {
        uint32_t entry = CALL_CDECL(0x40cab0);
        uint32_t id = (*(uint32_t *)entry) & 0xfff;
        uint32_t a = CALL_CDECL(0x402800, id);
        uint32_t b = CALL_CDECL(0x4027b0, id);
        uint16_t A = (uint16_t)a;
        uint16_t B = (uint16_t)b;
        uint32_t chosen;
        if (B <= A) {
            chosen = CALL_CDECL(0x402800, id);
        } else {
            chosen = CALL_CDECL(0x4027b0, id);
        }
        esi = chosen & 0xffff;
    }

    uint8_t byte1 = *((volatile uint8_t *)p + 2);
    uint16_t word1 = *(volatile uint16_t *)p;
    uint32_t bit1 = byte1 & 1;
    r = (int32_t)CALL_CDECL(0x5af5a0, bit1, (uint32_t)word1, 0);
    if (r < 0) {
        return 0;
    }

    uint32_t entry2 = CALL_CDECL(0x40cab0);
    uint8_t byte2 = *((volatile uint8_t *)p + 2);
    uint32_t id2 = (*(uint32_t *)entry2) & 0xfff;
    uint32_t bit2 = byte2 & 1;

    uint8_t *frame = (uint8_t *)guest_frame();
    volatile int32_t *outA = (volatile int32_t *)(frame + 0x14);
    volatile int32_t *outB = (volatile int32_t *)(frame + 0x0c);

    CALL_CDECL(0x5aff10, (uint32_t)(1 - bit2), (uint32_t)outA, (uint32_t)outB, 1);

    int32_t va = *outA;
    int32_t vb = *outB;
    int32_t edx = (va > vb) ? va : vb;
    int32_t s = (int32_t)esi;
    if (s <= edx) {
        s = edx;
    }
    esi = (uint32_t)s;

    uint32_t v = CALL_CDECL(0x4027b0, id2);
    if ((uint16_t)v > 0x6a4) {
        uint32_t u = CALL_CDECL(0x402800, id2) & 0xffff;
        if ((int32_t)u >= (int32_t)esi) {
            return 1;
        }
    }
    uint32_t w = CALL_CDECL(0x402740, id2);
    if ((uint16_t)w == 1) {
        return 1;
    }
    return 0;
}
