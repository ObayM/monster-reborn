#include "../decomp.h"

/* decrements up to two reference counts and clears associated flags when they reach zero */
GAME_FN(0x48dcd0, THISCALL, uint32_t, Chat_Update, (uint8_t *self)) {
    uint32_t *counter = (uint32_t *)(self + 0x1b8);
    uint8_t *flag = self + 0x20;
    int32_t count = 2;

    do {
        uint32_t value = *counter;
        if (value != 0) {
            value -= 1;
            *counter = value;
            if (value == 0) {
                *flag = 0;
            }
        }
        counter += 1;
        flag += 0xc4;
        count -= 1;
    } while (count != 0);

    return (uint32_t)(self + 0x1c0);
}
