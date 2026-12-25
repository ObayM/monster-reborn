#include "../types/duel.h"

/* advances a counter by 8 and records whether it is still below 0x144 */
GAME_FN(0x453540, THISCALL, uint32_t, ShuffleEffect_Update, (Effect *effect)) {
    int32_t count = FIELD(int32_t, effect, 0x14) + 8;
    FIELD(int32_t, effect, 0x14) = count;
    uint32_t running = count < 0x144;
    FIELD(uint8_t, effect, 0x4) = (uint8_t)running;
    return (uint32_t)count & 0xffffff00u | running;
}
