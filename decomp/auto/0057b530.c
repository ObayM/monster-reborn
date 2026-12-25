#include "../decomp.h"

GAME_FN(0x57b530, CDECLCALL, uint32_t, Target_OtherSpellOrTrap, (uint32_t param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t mode = (param_2 >> 8) & 0xff;

    if (mode < 5 || mode > 10)
        return 0;

    uint32_t bit = low & 1;
    uint32_t offset = mode * 0x90 + bit * 0xd44;
    if ((*(uint32_t *)(ADDR(Place_Card) + offset) & 0xfff) == 0)
        return 0;

    uint32_t field = *(uint16_t *)(param_1 + 2);
    if (low != (field & 1))
        return 1;
    if (mode != ((field >> 1) & 0x1f))
        return 1;

    return 0;
}
