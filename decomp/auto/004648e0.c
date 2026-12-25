#include "../decomp.h"

/* calls 0x464580, then 0x464c80 if the third argument is positive or SlotList_Consume if it is negative */
GAME_FN(0x4648e0, THISCALL, void, sub_4648e0, (uint32_t self, uint32_t a, uint32_t b, int32_t c)) {
    CALL(sub_464580, self, a, b, c);
    if (c > 0) {
        CALL(sub_464c80, self, b, a, 1);
        return;
    }
    if (c < 0) {
        CALL(SlotList_Consume, self, b, a, 1);
    }
}
