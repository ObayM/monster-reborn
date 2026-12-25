#include "../decomp.h"

/* adjusts the this pointer past an embedded header and tail-calls the real method */
GAME_FN(0x493620, THISCALL, uint32_t, Mp3File_TellThunk, (uint32_t self)) {
    uint32_t header = *(uint32_t *)(self - 4);
    return CALL(Mp3File_Tell, self - header);
}
