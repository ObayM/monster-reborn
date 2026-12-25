#include "../types/std.h"

/* tail-calls the source's vtable 0x20 method through an adjusted this, or returns 0 without a source */
GAME_FN(0x4923e0, THISCALL, uint32_t, PcmReader_GetSize, (uint8_t *self)) {
    uint8_t *reader = self - *(int32_t *)(self - 4);
    void *source = FIELD(void *, reader, -0xc);
    if (source == NULL) return 0;
    return VCALL(source, 0x20);
}
