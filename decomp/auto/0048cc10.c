#include "../decomp.h"

/* advances a state counter and periodic value, resetting the counter every 64 calls */
typedef struct State48cc10 State48cc10;
struct State48cc10 {
    uint8_t pad[0x14];
    int32_t value;      /* 0x14 */
    uint8_t flag;       /* 0x18 */
    uint8_t pad19[3];
    uint32_t index;     /* 0x1c */
    uint32_t counter;   /* 0x20 */
};
_Static_assert(offsetof(State48cc10, value) == 0x14 &&
               offsetof(State48cc10, flag) == 0x18 &&
               offsetof(State48cc10, index) == 0x1c &&
               offsetof(State48cc10, counter) == 0x20,
               "State48cc10");

GAME_FN(0x48cc10, THISCALL, uint32_t, TutorialBustUp_Update, (State48cc10 *self)) {
    if (self->flag == 0) {
        uint32_t v = (uint32_t)self->value;
        uint32_t sub = (self->value > 0) ? 0x10u : 0u;
        self->value = (int32_t)(v - sub);
    } else {
        uint32_t v = (uint32_t)self->value;
        uint32_t add = (self->value < 0x100) ? 0x10u : 0u;
        self->value = (int32_t)(v + add);
    }

    self->index = (self->index + 1u) & 0xffu;
    self->counter = self->counter + 1u;

    uint32_t r = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister));
    r &= 0x3fu;
    if (r == 0) {
        self->counter = 0;
    }
    return r;
}
