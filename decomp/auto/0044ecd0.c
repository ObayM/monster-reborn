#include "../decomp.h"

/* picks the index of the array element closest to (param - this->base) and stores it at +0x28 */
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

/* replicates cdq / xor / sub absolute value, including INT_MIN -> INT_MIN */
static int32_t EcdCdaqAbs(int32_t v) {
    int32_t s = (v < 0) ? -1 : 0;
    return (int32_t)(((uint32_t)v ^ (uint32_t)s) - (uint32_t)s);
}

/* Puts the cursor at the character nearest to a screen x. */
GAME_FN(0x44ecd0, THISCALL, int32_t, TextInput_SetCursorAt, (EcdIndexObj *self, int32_t param)) {
    int32_t target = (int32_t)((uint32_t)param - (uint32_t)self->base);
    int32_t bestIndex = 0;
    int32_t i = 0;

    for (;;) {
        int32_t count;
        if (self->begin == NULL) {
            count = 0;
        } else {
            int32_t diff = (int32_t)((uint32_t)(uintptr_t)self->end - (uint32_t)(uintptr_t)self->begin);
            count = diff >> 2;
        }
        if (i >= count) break;

        int32_t bestAbs = EcdCdaqAbs((int32_t)((uint32_t)self->begin[bestIndex] - (uint32_t)target));
        int32_t curAbs = EcdCdaqAbs((int32_t)((uint32_t)self->begin[i] - (uint32_t)target));
        if (bestAbs > curAbs) {
            bestIndex = i;
        }
        i++;
    }

    self->selected = bestIndex;
    self->flag = 0;
    return bestIndex;
}
