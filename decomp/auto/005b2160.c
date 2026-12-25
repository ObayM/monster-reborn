#include "../decomp.h"

/* counts active entries and checks whether a limit is met and whether any special card is present */
GAME_FN(0x5b2160, CDECLCALL, uint32_t, sub_5b2160, (uint8_t *param_1)) {
    uint32_t count = 0;

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t base = Place_Card + (i & 1u) * 0xd44u;
        for (uint32_t j = 0; j < 5; j++) {
            uint32_t v = *(const uint32_t *)(base + j * 0x90u);
            uint32_t card = v & 0xfffu;
            if (card != 0) {
                if (CALL(Card_IsEffectMonster, card) != 0) {
                    count++;
                }
            }
        }
    }

    uint32_t sel = (uint32_t)(param_1[2] & 1u);
    uint32_t other = (-1u - sel) & 1u;
    uint32_t limit = *(const uint16_t *)(Player_LifePoints + other * 0xd44u);

    if ((int32_t)limit <= (int32_t)(count * 500u)) {
        return 1;
    }

    uint32_t count2 = 0;
    for (uint32_t esi = 0; esi < 0x2d0u; esi += 0x90u) {
        uint32_t b = (uint32_t)(param_1[2] & 1u);
        uint32_t o = (-1u - b) & 1u;

        uint32_t off1 = esi + o * 0xd44u;
        if ((*(const uint32_t *)(Place_Card + off1) & 0xfffu) != 0 &&
            (*(const uint8_t *)(Place_Flags + off1) & 2u) == 0) {
            count2++;
        }

        uint32_t off2 = esi + b * 0xd44u;
        if ((*(const uint32_t *)(Place_Card + off2) & 0xfffu) != 0 &&
            (*(const uint8_t *)(Place_Flags + off2) & 2u) == 0) {
            uint32_t card = *(const uint16_t *)(Place_Card + off2) & 0xfffu;
            if (CALL(Card_IsSpecial_567620, card, 0xffffffffu) != 0) {
                return 0;
            }
        }
    }

    return count2 > 0;
}
