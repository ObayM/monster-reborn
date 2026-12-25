#include "../decomp.h"

/* updates input-state words at Duel_Terrain/0xa577fa/0xa577fe and posts input events */
GAME_FN(0x5b9f50, CDECLCALL, uint32_t, sub_5b9f50, (void)) {
    uint8_t al = GAME_VAR(uint8_t, Duel_Seats);
    uint16_t fa = GAME_VAR(uint16_t, 0xa577fa);

    GAME_VAR(uint16_t, Duel_Terrain) &= 0xffefu;
    fa = (uint16_t)((fa & 0xfffeu) | ((uint32_t)(al >> 3) & 1u));
    GAME_VAR(uint16_t, 0xa577fa) = fa;

    uint32_t st = GAME_VAR(uint32_t, Duel_Seats);
    if ((st & 0x180u) == 0x80u) {
        GAME_VAR(uint16_t, Duel_Seats) &= 0xfdffu;
        CALL(sub_5bc580, 0);
        return 1;
    }

    if ((fa & 0x10u) != 0) {
        uint8_t t = (uint8_t)((uint8_t)(~al) ^ (uint8_t)fa);
        if ((t & 1u) == 0)
            return 1;
    }
    if ((GAME_VAR(uint16_t, 0xa577fe) >> 8) != 0)
        return 1;

    CALL(Event_Post_5b9170, 0x14, 0, 0, 0);
    CALL(Event_Post_5b9170, 0x10, 0, 0, 0);

    uint16_t fa2 = GAME_VAR(uint16_t, 0xa577fa);
    uint32_t ev1 = (((uint32_t)fa2 << 15) & 0xffffu) | 0x61u;
    CALL(Event_Post_5b9170, ev1, 0, 5, 0);

    uint8_t fa3 = GAME_VAR(uint8_t, 0xa577fa);
    CALL(Event_Post_5b9170, ((fa3 & 1u) == 0u) ? 0x8061u : 0x61u, 0, 5, 0);

    uint16_t fe = GAME_VAR(uint16_t, 0xa577fe);
    uint32_t edx = (fe & 0xff00u) + 0x100u;
    edx ^= (uint32_t)(fe & 0xffu);
    GAME_VAR(uint16_t, 0xa577fe) = (uint16_t)edx;
    return 0;
}
