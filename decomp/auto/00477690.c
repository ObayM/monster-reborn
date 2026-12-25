#include "../decomp.h"

GAME_FN(0x477690, THISCALL, void, DashRect_Update, (uint8_t *self)) {
    if (self[0x148] != 0) {
        FIELD(uint32_t, self, 0x130) += 1;
    }
}
