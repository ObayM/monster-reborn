#include "../decomp.h"

typedef struct TimerCtx TimerCtx;
struct TimerCtx {
    uint8_t unknown_00[4]; /* 0x00 */
    uint8_t flag;          /* 0x04 */
    uint8_t pad_05[11];    /* 0x05 */
    uint32_t value;        /* 0x10 */
};
_Static_assert(offsetof(TimerCtx, flag) == 4 && offsetof(TimerCtx, value) == 0x10, "TimerCtx");

GAME_FN(0x450590, THISCALL, uint32_t, ActivateEffect_Update, (TimerCtx *self)) {
    uint32_t v;
    uint8_t al;

    if (self->value == 0) {
        CALL(Sound_Play, 0x1000000d, 0);
    }
    v = self->value + 0x10;
    self->value = v;
    al = ((int32_t)v <= 0x100) ? 1 : 0;
    self->flag = al;
    return (v & 0xffffff00u) | al;
}
