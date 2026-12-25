#include "../decomp.h"

/* per-tick animation step: advances counters at 0x150 and 0x14c, fires a callback when 0x150 reaches 0x200 */
GAME_FN(0x481370, THISCALL, void, PhaseButtons_Update, (uint32_t self)) {
    int32_t v = FIELD(int32_t, self, 0x150);
    if (v < 0x200) {
        v += 8;
        FIELD(int32_t, self, 0x150) = v;
        if (v == 0x200) {
            uint32_t obj = FIELD(uint32_t, self, 0xb8);
            CALL_THIS(FIELD(uint32_t, obj, 0x14), self + 0xb8, 0);
            int32_t id = FIELD(int32_t, self, 0x148);
            if (id != -1) {
                CALL(PhaseName_Show, self + 0x10, FIELD(uint32_t, self, 0x144), (uint32_t)id);
                FIELD(int32_t, self, 0x14c) = 0;
                return;
            }
        }
    } else {
        int32_t w = FIELD(int32_t, self, 0x14c);
        if (w < 0x100) {
            if (FIELD(int32_t, self, 0x148) == 3 && w >= 0x40 && w < 0x80) {
                FIELD(int32_t, self, 0x14c) = w + 4;
                return;
            }
            FIELD(int32_t, self, 0x14c) = w + 8;
            return;
        }
        w += 8;
        FIELD(int32_t, self, 0x14c) = w;
        if (w >= 0x400) {
            FIELD(int32_t, self, 0x14c) = 0x100;
        }
    }
}
