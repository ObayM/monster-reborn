#include "../decomp.h"

/* checks whether a card can be played under the current global state */
GAME_FN(0x580870, CDECLCALL, uint32_t, Card_CheckPlayable_580870,
        (uint32_t card, uint32_t unused, uint32_t flag)) {
    uint16_t field;
    uint16_t state;
    uint32_t index;
    uint32_t i;
    uint32_t count;

    if (flag != 0) {
        return 0;
    }

    field = *(uint16_t *)(card + 2);
    state = GAME_VAR(uint16_t, 0xa577fa);

    if ((field ^ state) & 1) {
        if ((state & 0x0e) != 6) {
            goto finish;
        }
    } else {
        if ((state & 0x0e) != 4 && (state & 0x0e) != 8) {
            goto finish;
        }
    }

    index = field & 1;
    i = 0;
    count = *(uint8_t *)(Player_HandCount + index * 0xd44);

    if (count != 0) {
        do {
            uint16_t entry = *(uint16_t *)(Player_Hand + (index * 0x351 + i) * 4);
            uint32_t arg2 = entry & 0xfff;

            if (CALL(Card_CheckPlayable_5aab90, index, arg2) != 0) {
                return 2;
            }

            i++;
            index = (*(uint8_t *)(card + 2)) & 1;
            count = *(uint8_t *)(Player_HandCount + index * 0xd44);
        } while ((int32_t)i < (int32_t)count);
    }

finish:
    field = *(uint16_t *)(card + 2);
    return (field & 0x3000) != 0x1000;
}
