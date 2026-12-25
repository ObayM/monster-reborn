#include "../decomp.h"

GAME_FN(0x5b1d30, CDECLCALL, uint32_t, Cpu_WantsMichizure, (uint8_t *self)) {
    uint32_t bit = FIELD(uint8_t, self, 2) & 1u;
    uint32_t side = 1u - bit;
    uint32_t r = CALL(Field_CountMonsters, side);
    return (int32_t)r > 0 ? 1u : 0u;
}
