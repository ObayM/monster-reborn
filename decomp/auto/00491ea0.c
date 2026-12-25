#include "../decomp.h"

/* queries a 64-bit value through the object at this-0x18 and returns it divided by 10000 */
GAME_FN(0x491ea0, THISCALL, uint32_t, DShowReader_GetPositionMs, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t multimedia = FIELD(uint32_t, self, -0x18);

    *(uint32_t *)(frame + 0x0c) = 0;
    *(uint32_t *)(frame + 0x10) = 0;
    *(uint32_t *)(frame + 0x04) = 0;
    *(uint32_t *)(frame + 0x08) = 0;
    *(uint32_t *)(frame + 0x14) = 0;
    *(uint32_t *)(frame + 0x18) = 0;

    if (multimedia == 0) {
        return 0xffffffff;
    }

    uint32_t vtbl = *(uint32_t *)multimedia;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + 0x10), vtbl, multimedia,
                                (uint32_t)(uintptr_t)(frame + 0x14),
                                (uint32_t)(uintptr_t)(frame + 0x04),
                                (uint32_t)(uintptr_t)(frame + 0x0c));
    if (result != 0) {
        return 0xffffffff;
    }

    return CALL(Crt_DivideI64, *(uint32_t *)(frame + 0x04), *(uint32_t *)(frame + 0x08), 10000, 0);
}
