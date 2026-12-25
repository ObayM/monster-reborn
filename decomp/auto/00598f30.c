#include "../decomp.h"

/* scans the selected side's card slots for an entry matching the given card id; returns 1 if found */
GAME_FN(0x598f30, CDECLCALL, uint32_t, Side_HasMatchingCard, (uint32_t side, uint32_t cardIndex)) {
    uint32_t baseIndex = (side & 1u) * 0x351u;
    uint16_t i = 0;

    if (FIELD(uint8_t, (void *)Player_HandCount, baseIndex * 4u) != 0) {
        do {
            uint32_t idx = (uint32_t)i + baseIndex;
            uint32_t idArg = (uint32_t)FIELD(uint16_t, (void *)Player_Hand, idx * 4u) & 0xfffu;
            uint32_t idResult = CALL(Card_Kind, idArg);
            uint32_t target = FIELD(uint32_t, (void *)0x5ed060, cardIndex * 4u) & 0x1fffu;

            if ((uint16_t)idResult == (uint16_t)target) {
                uint32_t rec = FIELD(uint32_t, (void *)Player_Hand, idx * 4u);
                uint32_t r = CALL(Card_IsProhibited, rec & 0xfffu, 0xffffffffu);
                if (r == 0) {
                    return 1;
                }
            }

            i = (uint16_t)(i + 1);
        } while (i < (uint16_t)FIELD(uint8_t, (void *)Player_HandCount, baseIndex * 4u));
    }

    return 0;
}
