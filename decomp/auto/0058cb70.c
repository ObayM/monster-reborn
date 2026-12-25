#include "../decomp.h"

/* mode-dependent update of a small object, posting events and advancing its state */
GAME_FN(0x58cb70, CDECLCALL, uint32_t, sub_58cb70, (uint8_t *p)) {
    uint32_t mode;
    uint32_t r;

    if (FIELD(uint8_t, p, 4) & 4) {
        return (uint32_t)p & 0xffff0000u;
    }

    mode = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);

    if (mode == 0x7e) {
        uint16_t w6 = FIELD(uint16_t, p, 6);
        uint16_t gw = GAME_VAR(uint16_t, Question_Result);
        uint16_t w2 = FIELD(uint16_t, p, 2);
        uint16_t transformed = (uint16_t)(w2 << 15);
        transformed = (uint16_t)(transformed | 0x00c7u);

        FIELD(uint16_t, p, 8) = gw;
        r = CALL(Event_Post, (uint32_t)transformed, (uint32_t)gw,
                       (uint32_t)w6, 0u);
        return (r & 0xffff0000u) | 0x0064u;
    }

    if (mode == 0x7f) {
        uint16_t gw = GAME_VAR(uint16_t, Question_Result);
        uint32_t bit = (uint32_t)FIELD(uint8_t, p, 2) & 1u;

        FIELD(uint16_t, p, 6) = gw;
        r = CALL(Question_OpponentsHandCard, 1u - bit);
        return (r & 0xffff0000u) | 0x007eu;
    }

    if (mode == 0x80) {
        uint32_t bit = (uint32_t)FIELD(uint8_t, p, 2) & 1u;

        r = CALL(Question_OpponentsHandCard, bit);
        return (r & 0xffff0000u) | 0x007fu;
    }

    return (uint32_t)p & 0xffff0000u;
}
