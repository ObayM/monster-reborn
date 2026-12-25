#include "../decomp.h"

/* copies the low 3 bytes of *src into dst when they differ from this->first 3 bytes */
GAME_FN(0x4c7540, THISCALL, void, Keyed24_Copy, (uint32_t *self, uint8_t *dst, uint32_t *src)) {
    if ((*src ^ *self) & 0xffffff) {
        uint8_t srcByte0 = (uint8_t)*src;
        uint8_t srcByte1 = *((uint8_t *)src + 1);
        uint8_t srcByte2 = *((uint8_t *)src + 2);
        dst[2] = srcByte2;
        dst[1] = srcByte1;
        dst[0] = srcByte0;
    }
}
