#include "../decomp.h"

/* CRT small-block heap: commit a new 32KB group in a region and initialise its headers and free lists */
GAME_FN(0x5ca9d3, CDECLCALL, int32_t, sbh_AllocNewGroup_5ca9d3, (uint32_t region)) {
    uint32_t esi = FIELD(uint32_t, region, 0x10);
    uint32_t mask = FIELD(uint32_t, region, 0x8);
    uint32_t ebx = 0;
    while ((int32_t)mask >= 0) {
        mask <<= 1;
        ebx++;
    }
    uint32_t local = ebx * 0x204 + esi + 0x144;
    uint32_t p = local;
    for (int i = 0; i < 0x3f; i++) {
        FIELD(uint32_t, p, 8) = p;
        FIELD(uint32_t, p, 4) = p;
        p += 8;
    }
    uint32_t edi = (ebx << 15) + FIELD(uint32_t, region, 0xc);
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da204), edi, 0x8000, 0x1000, 4);
    if (r == 0) {
        return -1;
    }
    uint32_t edx = edi + 0x7000;
    if (!(edi > edx)) {
        uint32_t eax = edi + 0x10;
        uint32_t ecx;
        do {
            FIELD(uint32_t, eax, -8) = 0xffffffff;
            FIELD(uint32_t, eax, 0xfec) = 0xffffffff;
            ecx = eax + 0xffc;
            FIELD(uint32_t, eax, -4) = 0xff0;
            FIELD(uint32_t, eax, 0) = ecx;
            ecx = eax - 0x1004;
            FIELD(uint32_t, eax, 4) = ecx;
            FIELD(uint32_t, eax, 0xfe8) = 0xff0;
            eax += 0x1000;
            ecx = eax - 0x10;
        } while (ecx <= edx);
    }
    uint32_t a = local + 0x1f8;
    uint32_t c = edi + 0xc;
    FIELD(uint32_t, a, 4) = c;
    FIELD(uint32_t, c, 8) = a;
    c = edx + 0xc;
    FIELD(uint32_t, a, 8) = c;
    FIELD(uint32_t, c, 4) = a;
    FIELD(uint32_t, esi, ebx * 4 + 0x44) = 0;
    FIELD(uint32_t, esi, ebx * 4 + 0xc4) = 1;
    uint8_t al = FIELD(uint8_t, esi, 0x43);
    FIELD(uint8_t, esi, 0x43) = (uint8_t)(al + 1);
    if (al == 0) {
        FIELD(uint32_t, region, 4) |= 1;
    }
    FIELD(uint32_t, region, 8) &= ~(0x80000000u >> (ebx & 31));
    return (int32_t)ebx;
}
