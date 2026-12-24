#include "../decomp.h"

/* Builds and normalizes a 3-dword accumulator from a byte string, then stores a 16-bit exponent field. */
GAME_FN(0x5ce951, CDECLCALL, uint32_t, sub_5ce951, (char *str, uint32_t count, uint32_t *out)) {
    uint32_t tmp[3];
    uint32_t exp = 0x404eu;
    uint32_t eax_val = count;

    out[0] = 0;
    out[1] = 0;
    out[2] = 0;

    if (count != 0) {
        uint32_t remaining = count;
        do {
            tmp[0] = out[0];
            tmp[1] = out[1];
            tmp[2] = out[2];

            CALL_CDECL(0x5ce8f6, out);
            CALL_CDECL(0x5ce8f6, out);
            CALL_CDECL(0x5ce898, out, tmp);
            CALL_CDECL(0x5ce8f6, out);

            tmp[1] = 0;
            tmp[2] = 0;
            tmp[0] = (uint32_t)(int32_t)(*(signed char *)str);

            eax_val = CALL_CDECL(0x5ce898, out, tmp);

            str++;
            remaining--;
        } while (remaining != 0);
    }

    while (out[2] == 0) {
        uint32_t ecx_val = out[1];
        uint32_t eax_tmp = ecx_val >> 16;
        out[2] = eax_tmp;

        uint32_t old0 = out[0];
        uint32_t esi_val = old0 >> 16;
        ecx_val <<= 16;
        esi_val |= ecx_val;
        uint32_t new0 = old0 << 16;

        exp += 0xfff0u;
        out[1] = esi_val;
        out[0] = new0;
        eax_val = new0;
    }

    while ((out[2] & 0x8000u) == 0) {
        eax_val = CALL_CDECL(0x5ce8f6, out);
        exp += 0xffffu;
    }

    uint32_t final_eax = (eax_val & 0xFFFF0000u) | (exp & 0xFFFFu);
    FIELD(uint16_t, out, 0xa) = (uint16_t)exp;
    return final_eax;
}
