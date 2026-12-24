#include "../decomp.h"

/* advances a counter by 8 and records whether it is still below 0x300 */
typedef struct Counter Counter;
struct Counter {
    uint8_t pad0[4];   /* 0x00 */
    uint8_t flag;      /* 0x04 */
    uint8_t pad1[11];  /* 0x05 */
    int32_t count;     /* 0x10 */
};
_Static_assert(offsetof(Counter, flag) == 4 && offsetof(Counter, count) == 0x10, "Counter");

GAME_FN(0x456b70, THISCALL, void, Counter_Advance_456b70, (Counter *self)) {
    int32_t v = self->count + 8;
    self->count = v;
    self->flag = (v < 0x300) ? 1 : 0;
}
