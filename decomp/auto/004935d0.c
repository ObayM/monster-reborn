#include "../decomp.h"

/* advances the stream position by the given byte count and updates the logical offset */
GAME_FN(0x4935d0, THISCALL, uint32_t, Stream_Seek_4935d0, (uint8_t *self, uint32_t distance)) {
    self = self - *(uint32_t *)(self - 4);
    if (distance == 0) {
        return 0;
    }
    if (*(uint8_t *)(self - 0x38) == 0) {
        return 0xffffffff;
    }
    *(uint32_t *)(self - 0x10) = *(uint32_t *)(self - 0x10) - distance;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da19c), *(uint32_t *)(self - 0x34), distance, 0, 1);
}
