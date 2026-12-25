#include "../decomp.h"

/* examines three card IDs against two per-player slot tables and returns whether any active slot matched */
GAME_FN(0x5ab3f0, CDECLCALL, uint32_t, sub_5ab3f0, (uint32_t player)) {
    static const uint32_t ids[3] = { 0x2e1, 0x2f4, 0x320 };
    int32_t count;
    uint32_t k;

    count = (int32_t)CALL(CountActiveSlots_56a000, player);
    if ((int32_t)CALL(sub_5699c0, 0x58a) > 0)
        return 0;

    for (k = 0; k < 3; k++) {
        uint32_t id = ids[k];
        uint32_t cardId = CALL(Card_GetIntID, (uint32_t)(uint16_t)id) & 0xffffu;
        uint32_t baseA = 0xa55d74u + (player & 1u) * 0xd44u;
        uint32_t baseB = 0xa55d74u + ((1u - (player & 1u)) & 1u) * 0xd44u;
        uint32_t flag = 0;
        uint32_t i;

        for (i = 0; i < 5; i++) {
            uint32_t addr = baseA + i * 0x90u;
            if ((*(volatile uint32_t *)addr & 0xfffu) == cardId) {
                if (CALL(sub_56a140, player, player, i) != 0) {
                    flag = 1;
                    if (CALL(sub_569e10, player, i) != 0)
                        count++;
                }
            }
        }
        for (i = 0; i < 5; i++) {
            uint32_t addr = baseB + i * 0x90u;
            if ((*(volatile uint32_t *)addr & 0xfffu) == cardId) {
                if (CALL(sub_56a140, player, 1u - player, i) != 0) {
                    if (*(volatile uint8_t *)(addr + 6u) & 2u) {
                        flag = 1;
                        break;
                    }
                }
            }
        }
        if (CALL(Player_CountCardsWithId_56d2c0, player, id) == 0 && flag == 0)
            return 0;
    }
    return count != 0 ? 1u : 0u;
}
