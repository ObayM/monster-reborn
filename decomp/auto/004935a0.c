#include "../decomp.h"

/* seek the underlying file to the stored position, then sync the cached position */
GAME_FN(0x4935a0, THISCALL, int32_t, Mp3File_Rewind, (uint8_t *self)) {
    /* this is the trailing base subobject, so the Mp3File's own fields sit at negative offsets */
    if (FIELD(uint8_t, self, -0x38) == 0)
        return -1;
    WIN32(SetFilePointer,
             FIELD(uint32_t, self, -0x34),  /* hFile */
             FIELD(uint32_t, self, -0x8),   /* lDistanceToMove */
             0,                             /* lpDistanceToMoveHigh */
             0);                            /* FILE_BEGIN */
    FIELD(uint32_t, self, -0x10) = FIELD(uint32_t, self, -0xc);
    return 0;
}
