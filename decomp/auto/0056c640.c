#include "../decomp.h"

GAME_FN(0x56c640, CDECLCALL, void, Banished_AddCard, (uint32_t *param_1, uint32_t param_2)) {
    uint32_t v = *param_1;
    uint32_t sel = (v >> 12) & 1;
    uint8_t *cnt = (uint8_t *)ADDR(Player_BanishedCount) + 0xd44u * sel;
    uint32_t b = *cnt;

    if ((v & 0xfff) != 0) {
        uint32_t r1 = CALL(Card_Kind, v & 0xfff);
        if ((uint16_t)r1 >= 0x780) {
            uint32_t r2 = CALL(Card_Kind, (*param_1) & 0xfff);
            if ((uint16_t)r2 <= 0x783)
                return;
        }
        {
            uint32_t *dst = (uint32_t *)(ADDR(Player_Banished) + 4u * (b + 0x351u * sel));
            uint32_t w, nb;
            CALL(Card_Copy, dst, param_1);
            *(uint16_t *)(ADDR(Player_BanishedHow) + 2u * (b + 0x6a2u * sel)) = (uint16_t)param_2;
            w = *(uint16_t *)cnt;
            nb = ((((w + 1u) & 0xffu) ^ (w & 0xffu)) ^ w) & 0xffffu;
            *(uint16_t *)cnt = (uint16_t)nb;
        }
    }
}
