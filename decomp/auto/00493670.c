#include "../decomp.h"

/* returns a field of an object found via an offset stored just before `this` */
GAME_FN(0x493670, THISCALL, uint32_t, Mp3File_GetDataSize, (uint8_t *self)) {
    uint32_t header = *(uint32_t *)(self - 4);
    return *(uint32_t *)(self - header - 0xc);
}
