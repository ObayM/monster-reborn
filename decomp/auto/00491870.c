#include "../decomp.h"

/* Returns the ACM stream's output size in bytes, or 0 if acmStreamSize fails. */
GAME_FN(0x491870, THISCALL, uint32_t, AcmStream_GetOutputSize_491870, (uint8_t *self))
{
    uint8_t *base = self - *(uint32_t *)(self - 4);
    uint8_t *obj = *(uint8_t **)(base - 0xc);
    uint32_t vfunc = *(uint32_t *)(*(uint32_t *)obj + 0x20);
    uint32_t inSize = CALL_THIS(vfunc, obj);
    uint32_t stream = *(uint32_t *)(base - 0x24);
    uint32_t out = (uint32_t)(uintptr_t)base;
    uint32_t err = CALL_STD(0x5cff00, stream, inSize, &out, 0);

    return err == 0 ? out : 0;
}
