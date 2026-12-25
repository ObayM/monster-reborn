#include "../decomp.h"

/* Advances the summon animation by 8 and stays active while it has not reached its end */
GAME_FN(0x44f9f0, THISCALL, uint32_t, SummonEffect_Update, (uint8_t *self)) {
    uint32_t progress = FIELD(uint32_t, self, 0x10) + 8;
    FIELD(uint32_t, self, 0x10) = progress;
    uint8_t active = (int32_t)progress <= 0x100;
    FIELD(uint8_t, self, 0x4) = active;
    return (progress & 0xffffff00) | active;
}
