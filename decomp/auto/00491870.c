#include "../decomp.h"

/* Returns the ACM stream's output size in bytes, or 0 if acmStreamSize fails. */
GAME_FN(0x491870, THISCALL, uint32_t, AcmReader_GetOutputSize, (uint8_t *self))
{
    uint8_t *base = self - *(uint32_t *)(self - 4);
    uint8_t *source = *(uint8_t **)(base - 0xc);
    uint32_t get_size = *(uint32_t *)(*(uint32_t *)source + 0x20);
    uint32_t source_size = CALL_THIS(get_size, source);
    uint32_t stream = *(uint32_t *)(base - 0x24);
    uint32_t output_size = (uint32_t)(uintptr_t)base;
    uint32_t error = CALL_STD(0x5cff00, stream, source_size, &output_size, 0);

    return error == 0 ? output_size : 0;
}
