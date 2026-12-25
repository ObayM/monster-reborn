#include "../decomp.h"

GAME_FN(0x58f5d0, CDECLCALL, uint32_t, Run_TypeZeroMagicCrusher, (uint8_t *p)) {
    if ((*(uint8_t *)(p + 4) & 4) == 0) {
        uint32_t packed = *(uint16_t *)(p + 2);
        uint32_t bit = packed & 1;
        uint32_t index = (packed >> 1) & 0x1f;
        uint32_t entry = ((uint32_t *)&GAME_VAR(uint32_t, Place_Card))[index * 0x24 + bit * 0x351];
        entry &= 0xfff;
        if ((uint16_t)entry == *(uint16_t *)p && *(uint16_t *)(p + 6) != 0) {
            uint32_t r = CALL(Player_TakeDamage, 1 - bit, 500);
            return r & 0xffff0000u;
        }
    }
    return 0;
}
