#include "../decomp.h"

/* seek the underlying file to the stored position, then sync the cached position */
GAME_FN(0x4935a0, THISCALL, int32_t, Stream_SyncPosition_4935a0, (uint8_t *self)) {
    if (*(uint8_t *)(self - 0x38) == 0)
        return -1;
    CALL_STD(GAME_VAR(uint32_t, 0x5da19c),
             *(uint32_t *)(self - 0x34),   /* hFile */
             *(uint32_t *)(self - 0x8),    /* lDistanceToMove */
             0,                            /* lpDistanceToMoveHigh */
             0);                           /* FILE_BEGIN */
    *(uint32_t *)(self - 0x10) = *(uint32_t *)(self - 0xc);
    return 0;
}
