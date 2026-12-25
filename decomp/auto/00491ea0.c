#include "../decomp.h"

/* asks the multimedia stream for its time and returns it divided by 10000 */
GAME_FN(0x491ea0, THISCALL, uint32_t, DShowReader_GetPositionMs, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t multimedia = FIELD(uint32_t, self, -0x18);
    /* slots of the original frame the stream writes into through the pointers it gets */
    uint32_t *time = (uint32_t *)(frame + 0x04);
    uint32_t *length = (uint32_t *)(frame + 0x0c);
    uint64_t *stamp = (uint64_t *)(frame + 0x14);

    time[0] = 0;
    time[1] = 0;
    length[0] = 0;
    length[1] = 0;
    *stamp = 0;

    if (multimedia == 0) {
        return 0xffffffff;
    }

    uint32_t vtbl = *(uint32_t *)multimedia;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + 0x10), vtbl, multimedia, stamp, time, length);
    if (result != 0) {
        return 0xffffffff;
    }

    return CALL(Crt_DivideI64, time[0], time[1], 10000, 0);
}
