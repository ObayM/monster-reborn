#include "../decomp.h"

/* advance a counter by 0x10 and record in a flag byte whether it is still below 0x100 (signed) */
typedef struct CounterState CounterState;
struct CounterState {
    uint8_t pad0[4];   /* 0x00 */
    uint8_t flag;      /* 0x04 */
    uint8_t pad1[11];  /* 0x05..0x0f */
    int32_t value;     /* 0x10 */
};
_Static_assert(offsetof(CounterState, flag) == 0x04 && offsetof(CounterState, value) == 0x10, "CounterState");

GAME_FN(0x450fb0, THISCALL, uint32_t, CounterState_Advance_450fb0, (CounterState *self)) {
    uint32_t v = (uint32_t)self->value + 0x10u;
    int32_t cmp = (int32_t)v;
    self->value = (int32_t)v;
    self->flag = (uint8_t)(cmp < 0x100);
    return (v & 0xffffff00u) | (uint32_t)self->flag;
}
