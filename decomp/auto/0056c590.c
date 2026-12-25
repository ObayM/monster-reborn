#include "../decomp.h"

GAME_FN(0x56c590, CDECLCALL, void, Grave_AddCard, (uint32_t *param_1)) {
    uint32_t v = *param_1;
    uint32_t side = (v >> 12) & 1;
    uint16_t *counter = (uint16_t *)(ADDR(Player_GraveCount) + side * 0xd44);
    uint32_t cnt = *(uint8_t *)counter;
    uint32_t *dst = (uint32_t *)(ADDR(Player_Grave) + (cnt + side * 0x351) * 4);

    if ((v & 0xfff) != 0) {
        uint16_t id = (uint16_t)CALL(Card_Kind, v & 0xfff);
        if (id < 0x780 || (uint16_t)CALL(Card_Kind, *param_1 & 0xfff) > 0x783) {
            uint32_t w;
            CALL(Card_Copy, dst, param_1);
            w = *counter;
            *counter = (uint16_t)((((w + 1) ^ w) & 0xff) ^ w);
        }
    }
}
