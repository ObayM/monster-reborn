#include "../decomp.h"

/* Calls virtual methods at offsets 0x40 and 0x10 on object at this - 0x34 */
GAME_FN(0x492c10, THISCALL, uint32_t, WavFile_Rewind, (void *self)) {
    char *obj = (char *)self - 0x34;
    CALL_THIS(((uint32_t *)*(void **)obj)[0x40 / 4], obj);
    return CALL_THIS(((uint32_t *)*(void **)obj)[0x10 / 4], obj, *(uint32_t *)((char *)self - 0x38));
}
