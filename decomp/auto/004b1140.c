#include "../decomp.h"

/* looks up a byte in the 0x606e04 table using a uint16 index read from *param_2, stores into *this */
GAME_FN(0x4b1140, THISCALL, void, sub_4b1140, (uint8_t *self, uint16_t *idx)) {
    uint32_t n = *(uint16_t *)idx;
    *self = *(uint8_t *)(0x606e04 + n);
}
