#include "../decomp.h"

/* counts entries in a card-table region whose kind byte, flag byte and card id match the selectors */
GAME_FN(0x56d8d0, CDECLCALL, uint32_t, sub_56d8d0_56d8d0,
        (uint32_t side, uint32_t idx, uint32_t cardParam, uint32_t matchByte))
{
    uint32_t count = 0;
    uint32_t bits = CALL_CDECL(0x4025d0, CALL_CDECL(0x402460, cardParam));

    if ((uint16_t)bits == 0x16 && CALL_CDECL(0x56c460, side, idx) != 0)
        return 0;

    uint32_t region = idx * 0x90 + (side & 1) * 0xd44;
    uint32_t i = 0;
    while (i < (uint32_t)*(uint16_t *)(0xa55d7e + region)) {
        uint8_t kind = *(uint8_t *)(0xa55dc0 + region + i * 2) & 0xf;
        if (kind == 1 || kind == 2 || kind == 6 || kind == 7 || kind == 8) {
            uint16_t w = *(uint16_t *)(0xa55d80 + region + i * 2);
            uint32_t lo = w & 0xff;
            uint32_t hi = w >> 8;
            uint32_t off = hi * 0x90 + (lo & 1) * 0xd44;
            uint32_t id = *(uint16_t *)(0xa55d74 + off) & 0xfff;
            if (lo == matchByte && (*(uint8_t *)(0xa55e00 + off) & 0x20) == 0) {
                uint32_t got = CALL_CDECL(0x4022e0, id);
                if ((uint16_t)got == (uint16_t)cardParam)
                    count++;
            }
        }
        i++;
    }
    return count;
}
