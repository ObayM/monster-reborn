#include "../decomp.h"

/* Scans 5 table entries for one having a nonzero mask and bit 1 clear */
GAME_FN(0x57f6a0, CDECLCALL, uint32_t, sub_57f6a0, (uint8_t *param)) {
    uint32_t sel = (uint32_t)((param[2] & 1) ^ 1);
    uint8_t *p = (uint8_t *)Place_Flags + sel * 0xd44;

    for (uint32_t i = 0; i < 5; i++, p += 0x90) {
        if ((*(uint32_t *)(p - 6) & 0xfff) != 0 && (p[0] & 2) == 0)
            return 1;
    }
    return 0;
}
