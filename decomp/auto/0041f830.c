#include "../types/chain_mark.h"

/* moves the fade-in on by 4, but waits at 0x80 until resumed; done at 0xc0 */
GAME_FN(0x41f830, THISCALL, int32_t, ChainMark_Step, (ChainMark *self))
{
    int32_t time = self->time;
    if (self->resume || time < 0x80) time += 4;
    self->time = time;
    self->active = time < 0xc0;
    return time;
}
