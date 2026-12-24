#include "../decomp.h"

/* for each index in [start, end), if the object's value is >= threshold, dispatch via vtable[3] */
typedef struct ThresholdList ThresholdList;
struct ThresholdList {
    void **vtbl;           /* 0x00 */
    uint8_t _pad[0x24];    /* 0x04 */
    int32_t *values;       /* 0x28 */
};
_Static_assert(offsetof(ThresholdList, values) == 0x28, "ThresholdList");

GAME_FN(0x549c90, THISCALL, void, ThresholdList_DispatchRange_549c90,
        (ThresholdList *self, int32_t start, int32_t end, int32_t threshold)) {
    for (int32_t i = start; i < end; i++) {
        if (self->values[i] >= threshold) {
            CALL_THIS(((uint32_t *)self->vtbl)[3], self, i);
        }
    }
}
