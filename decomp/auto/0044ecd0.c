#include "../decomp.h"

/* picks the index of the array element closest to (x - self->base) and stores it at +0x28 */
typedef struct EcdIndexObj EcdIndexObj;
struct EcdIndexObj {
    int32_t base;          /* 0x00 */
    uint8_t pad_04[0x24];  /* 0x04 */
    int32_t selected;      /* 0x28 */
    int32_t flag;          /* 0x2c */
    uint8_t pad_30[4];     /* 0x30 */
    int32_t *begin;        /* 0x34 */
    int32_t *end;          /* 0x38 */
};
_Static_assert(offsetof(EcdIndexObj, selected) == 0x28 && offsetof(EcdIndexObj, flag) == 0x2c &&
               offsetof(EcdIndexObj, begin) == 0x34 && offsetof(EcdIndexObj, end) == 0x38, "EcdIndexObj");

/* absolute value the way the original's cdq / xor / sub did it, INT_MIN stays INT_MIN */
static int32_t EcdCdaqAbs(int32_t v) {
    int32_t sign = (v < 0) ? -1 : 0;
    return (int32_t)(((uint32_t)v ^ (uint32_t)sign) - (uint32_t)sign);
}

/* Puts the cursor at the character nearest to a screen x. */
GAME_FN(0x44ecd0, THISCALL, int32_t, TextInput_SetCursorAt, (EcdIndexObj *self, int32_t x)) {
    int32_t target = (int32_t)((uint32_t)x - (uint32_t)self->base);
    int32_t best = 0;
    int32_t i = 0;

    for (;;) {
        int32_t count = 0;
        if (self->begin != NULL)
            count = (int32_t)((uint32_t)(uintptr_t)self->end - (uint32_t)(uintptr_t)self->begin) >> 2;
        if (i >= count) break;

        if (EcdCdaqAbs((int32_t)((uint32_t)self->begin[best] - (uint32_t)target)) >
            EcdCdaqAbs((int32_t)((uint32_t)self->begin[i] - (uint32_t)target)))
            best = i;
        i++;
    }

    self->selected = best;
    self->flag = 0;
    return best;
}
