#include "../decomp.h"

/* tail-jumps to vtable[0x20] of an object reached through an adjusted this pointer */
GAME_FN(0x4923e0, THISCALL, uint32_t, PcmReader_GetSize, (uint8_t *self)) {
    uint8_t *adjusted = self - *(int32_t *)(self - 4);
    uint32_t *obj = *(uint32_t **)(adjusted - 0xc);
    if (obj != NULL) {
        return CALL_THIS(*(uint32_t *)(*obj + 0x20), obj);
    }
    return 0;
}
