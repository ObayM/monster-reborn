#include "../decomp.h"

/* Handles a conditional player action, posting an event or updating state depending on global mode */
GAME_FN(0x589db0, CDECLCALL, uint16_t, sub_589db0, (uint8_t *p)) {
    uint32_t player = FIELD(uint8_t, p, 6) & 1;

    if ((FIELD(uint8_t, p, 4) & 4) != 0) {
        return 0;
    }

    uint32_t mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7f) {
        uint32_t idx = (uint32_t)GAME_VAR(uint16_t, Question_Result);
        uint32_t result = CALL(Card_At, player, 0xb, idx);
        uint32_t value = *(uint32_t *)result;

        CALL(Hand_ToDeck, player, idx, 1);

        uint32_t bit = (value >> 12) & 1;
        uint32_t eventCode = ((0u - bit) & 0x8000u) | 0x60u;
        CALL(Event_Post, eventCode, 1, 0, 0);
        return 100;
    }

    if (mode != 0x80) {
        return 0;
    }

    uint32_t paramBit = FIELD(uint8_t, p, 2) & 1;
    if (player == paramBit) {
        uint32_t word = (uint32_t)FIELD(uint16_t, p, 0);
        CALL(Question_HandCard, paramBit, word);
    } else {
        CALL(Question_OpponentsHandCard, paramBit);
    }
    return 0x7f;
}
