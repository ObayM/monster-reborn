#include "../decomp.h"

GAME_FN(0x5b9f50, CDECLCALL, uint32_t, Duel_Begin, (void)) {
    uint8_t al = Duel_Seats;
    uint16_t fa = GAME_VAR(uint16_t, ADDR(Duel_Phase));

    GAME_VAR(uint16_t, ADDR(Duel_Terrain)) &= 0xffefu;
    fa = (uint16_t)((fa & 0xfffeu) | ((uint32_t)(al >> 3) & 1u));
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = fa;

    uint32_t st = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    if ((st & 0x180u) == 0x80u) {
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) &= 0xfdffu;
        CALL(Event_ReadReplay, 0);
        return 1;
    }

    if ((fa & 0x10u) != 0) {
        uint8_t t = (uint8_t)((uint8_t)(~al) ^ (uint8_t)fa);
        if ((t & 1u) == 0)
            return 1;
    }
    if ((Duel_TurnStep >> 8) != 0)
        return 1;

    CALL(Event_Post, 0x14, 0, 0, 0);
    CALL(Event_Post, 0x10, 0, 0, 0);

    uint16_t fa2 = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    uint32_t ev1 = (((uint32_t)fa2 << 15) & 0xffffu) | 0x61u;
    CALL(Event_Post, ev1, 0, 5, 0);

    uint8_t fa3 = Duel_Phase;
    CALL(Event_Post, ((fa3 & 1u) == 0u) ? 0x8061u : 0x61u, 0, 5, 0);

    uint16_t fe = Duel_TurnStep;
    uint32_t edx = (fe & 0xff00u) + 0x100u;
    edx ^= (uint32_t)(fe & 0xffu);
    Duel_TurnStep = (uint16_t)edx;
    return 0;
}
