#include "../decomp.h"

/* Position inside the data chunk. */
GAME_FN(0x492c70, THISCALL, int32_t, WavFile_Tell, (void *self)) {
    uint8_t *emb = (uint8_t *)self - 0x34;
    uint32_t obj = *(uint32_t *)emb;
    int32_t r = (int32_t)CALL_THIS(*(uint32_t *)(obj + 0x14), emb);
    return r - *(int32_t *)((uint8_t *)self - 0x38);
}
