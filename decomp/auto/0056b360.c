#include "../decomp.h"

/* Scans two tables of unit slots and replaces a matching 16-bit entry */
GAME_FN(0x56b360, CDECLCALL, uint32_t, UnitTable_ReplaceId_56b360, (uint32_t param_1, uint32_t param_2))
{
    uint32_t low = param_1 & 0xff;
    uint32_t high = (param_1 >> 8) & 0xff;
    uint16_t value = (uint16_t)param_2;
    uint32_t outer;

    for (outer = 0; outer < 2; outer++) {
        uint8_t *block = (uint8_t *)0xa55d7e + (outer & 1) * 0xd44;
        uint32_t k;

        for (k = 0; k < 11; k++) {
            uint8_t *edi = block + k * 0x90;
            uint8_t *flags = edi - 0xa;
            uint32_t count;
            uint32_t i;
            uint8_t *ecx;

            if ((FIELD(uint32_t, flags, 0) & 0xfff) == 0)
                continue;

            count = FIELD(uint16_t, edi, 0);
            if (count == 0)
                continue;

            i = 0;
            ecx = edi + 2;
            do {
                uint16_t w = FIELD(uint16_t, ecx, 0);
                uint32_t lo = (uint32_t)(w & 0xff);
                uint32_t hi = (uint32_t)((w >> 8) & 0xff);
                uint8_t type = (uint8_t)(FIELD(uint8_t, ecx, 0x40) & 0x0f);

                if ((type == 2 || (type > 5 && type <= 7)) &&
                    lo == low && hi == high) {
                    FIELD(uint16_t, ecx, 0) = value;
                }

                i++;
                count = FIELD(uint16_t, edi, 0);
                ecx += 2;
            } while ((int32_t)i < (int32_t)count);
        }
    }

    return 2;
}
