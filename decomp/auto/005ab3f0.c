#include "../decomp.h"

/* examines three card IDs against two per-player slot tables and returns whether any active slot matched */
GAME_FN(0x5ab3f0, CDECLCALL, uint32_t, sub_5ab3f0, (uint32_t player)) {
    static const uint32_t ids[3] = { 0x2e1, 0x2f4, 0x320 };
    int32_t count;
    uint32_t k;

    count = (int32_t)CALL(Field_CountFreeZones, player);
    if ((int32_t)CALL(Field_CountActiveBoth, 0x58a) > 0)
        return 0;

    for (k = 0; k < 3; k++) {
        uint32_t id = ids[k];
        uint32_t cardId = CALL(Card_FromKind, (uint32_t)(uint16_t)id) & 0xffffu;
        uint32_t baseA = Place_Card + (player & 1u) * 0xd44u;
        uint32_t baseB = Place_Card + ((1u - (player & 1u)) & 1u) * 0xd44u;
        uint32_t flag = 0;
        uint32_t i;

        for (i = 0; i < 5; i++) {
            uint32_t addr = baseA + i * 0x90u;
            if ((*(volatile uint32_t *)addr & 0xfffu) == cardId) {
                if (CALL(Place_CanTribute, player, player, i) != 0) {
                    flag = 1;
                    if (CALL(Zone_IsUsable, player, i) != 0)
                        count++;
                }
            }
        }
        for (i = 0; i < 5; i++) {
            uint32_t addr = baseB + i * 0x90u;
            if ((*(volatile uint32_t *)addr & 0xfffu) == cardId) {
                if (CALL(Place_CanTribute, player, 1u - player, i) != 0) {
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
