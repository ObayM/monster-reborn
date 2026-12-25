#include "../decomp.h"

GAME_FN(0x5b2110, CDECLCALL, uint32_t, Cpu_WantsGiftOfMysticalElf, (uint8_t *param)) {
    uint32_t a;
    uint32_t b;
    uint32_t bit;

    bit = param[2] & 1;
    a = CALL(Field_CountMonstersIf, 1 - bit, 0, 0);

    bit = param[2] & 1;
    b = CALL(Field_CountMonstersIf, bit, 0, 0);

    if ((int32_t)(a + b) > 2) {
        bit = param[2] & 1;
        return CALL(Cpu_CheckRapidFireMagician, bit);
    }
    return 0;
}
