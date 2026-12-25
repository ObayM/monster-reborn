#include "../decomp.h"

/* busy while the timer at +0x10 has not passed the end time plus 0x40; the low byte is the answer */
GAME_FN(0x4584a0, THISCALL, uint32_t, BoardEffect_IsBusy, (void *self)) {
    uint32_t end = CALL(BoardEffect_GetEndTime, self) + 0x40;
    uint32_t busy = (int32_t)FIELD(uint32_t, self, 0x10) <= (int32_t)end;
    return (end & 0xffffff00) | (busy & 0xff);
}
