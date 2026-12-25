#include "../decomp.h"

GAME_FN(0x58a200, CDECLCALL, uint16_t, Run_GiftOfTheMysticalElf, (uint8_t *param)) {
    if ((param[4] & 0x04) != 0) {
        return 0;
    }

    uint32_t count1 = CALL(Field_CountMonsters, (uint32_t)1);
    uint32_t count0 = CALL(Field_CountMonsters, (uint32_t)0);
    uint32_t total = count1 + count0;

    if ((int32_t)total > 0) {
        CALL(Player_GainLife,
                   (uint32_t)(param[2] & 0x01),
                   total * 300u);
    }

    return 0;
}
