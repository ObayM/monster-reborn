#include "../decomp.h"

/* seeks forward in the mp3 file, relative to the data start the header records */
GAME_FN(0x4935d0, THISCALL, uint32_t, Mp3File_Seek, (uint8_t *self, uint32_t distance)) {
    uint32_t header = *(uint32_t *)(self - 4);
    uint8_t *file = self - header;
    if (distance == 0)
        return 0;
    if (*(uint8_t *)(file - 0x38) == 0)
        return 0xffffffff;
    *(uint32_t *)(file - 0x10) = *(uint32_t *)(file - 0x10) - distance;
    return WIN32(SetFilePointer, *(uint32_t *)(file - 0x34), distance, 0, 1);
}
