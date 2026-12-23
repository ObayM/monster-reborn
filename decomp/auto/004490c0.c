#include "../decomp.h"

/* advances a counter by 8 and triggers virtual callbacks when it reaches 0x280 */
typedef struct CounterState {
    uint8_t unk00[4];     /* 0x00 */
    uint8_t flag;         /* 0x04 */
    uint8_t pad05[0x0b];  /* 0x05 */
    uint32_t count;       /* 0x10 */
    uint32_t param;       /* 0x14 */
    uint32_t *target;     /* 0x18 */
} CounterState;
_Static_assert(offsetof(CounterState, flag) == 0x04 &&
               offsetof(CounterState, count) == 0x10 &&
               offsetof(CounterState, param) == 0x14 &&
               offsetof(CounterState, target) == 0x18, "CounterState");

GAME_FN(0x4490c0, THISCALL, uint32_t, Counter_Advance_4490c0, (CounterState *self)) {
    uint32_t value;
    uint32_t newCount;

    if (self->count == 0 && self->param != 0) {
        uint32_t *obj = self->target;
        uint32_t *vtbl = (uint32_t *)*obj;
        value = self->param * 2u + 1u;
        CALL_THIS(vtbl[2], obj, value, 0xffffffffu);
    }

    newCount = self->count + 8u;
    self->count = newCount;

    if ((int32_t)newCount >= 0x280) {
        uint32_t *obj = self->target;
        uint32_t *vtbl = (uint32_t *)*obj;
        CALL_THIS(vtbl[3], obj, 1u);

        obj = self->target;
        vtbl = (uint32_t *)*obj;
        value = self->param * 2u + 1u;
        {
            uint32_t result = CALL_THIS(vtbl[3], obj, value);
            self->flag = 0;
            return result;
        }
    }

    return newCount;
}
