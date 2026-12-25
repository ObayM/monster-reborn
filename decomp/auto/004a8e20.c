#include "../decomp.h"

/* per-frame update step: clears flag 0x230, then either finishes a pending state or runs the normal update chain */
GAME_FN(0x4a8e20, THISCALL, void, sub_4a8e20, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t p;
    FIELD(uint8_t, self, 0x230) = 0;
    p = CALL(ThreadTable_FindCurrent_494680);
    if (FIELD(uint8_t, p, 0x80) != 0) {
        return;
    }
    if (FIELD(uint8_t, self, 0x1e0) == 0) {
        if (CALL(sub_4ac0f0, self + 0x20) == 0) {
            return;
        }
        if ((arg2 & 0xff) != 0) {
            uint32_t ebp, edi, r;
            CALL(List_NotifyActive, self + 0x1bc, self);
            ebp = self + 0x1d4;
            if ((CALL(sub_549440, ebp) & 0xff) == 0) {
                edi = self + 0x120;
                r = CALL(sub_4ab990, edi);
                if (r != 0) {
                    CALL(TellAll_549490, ebp, r);
                    CALL(sub_4ab9d0, edi);
                }
            }
            CALL(List_NotifyActive, self + 0x1c8, self);
        }
        CALL(sub_4a9750, self, FIELD(uint32_t, self, 0x1a8));
        CALL(sub_4a8f00, self);
        CALL(Display_Present, self, arg1);
    } else {
        p = CALL(ThreadTable_FindCurrent_494680);
        if ((CALL(MessagePump_493d50, p) & 0xff) == 0) {
            return;
        }
        CALL(sub_4a8d50, self);
        FIELD(uint8_t, self, 0x1e0) = 0;
    }
}
