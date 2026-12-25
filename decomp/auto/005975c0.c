#include "../decomp.h"

/* switch on an event code to perform a few state checks and updates */
GAME_FN(0x5975c0, CDECLCALL, uint16_t, sub_5975c0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    switch (p3) {
    case 0:
    case 5:
        if (CALL(sub_57e160, p1, GAME_VAR(uint32_t, Duel_Seats) & 1u, p2, p3 + p4) != 0)
            return 8;
        return 0;

    case 0xb: {
        uint32_t elem = p4 + (p2 & 1u) * 0x351u;
        volatile uint16_t *rec = (volatile uint16_t *)(Player_Hand + elem * 4u);

        if ((int32_t)CALL(sub_57e0c0, (uint32_t)*rec & 0xfffu) <= 0)
            return 0;
        CALL(sub_45e240, 4u);
        if ((int32_t)CALL(sub_57e0c0, (uint32_t)*rec & 0xfffu) <= 1)
            return 0;
        if (CALL(sub_57e220, p1, p2, p4) != 0)
            return 8;
        return 0;
    }

    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf: {
        uint32_t a = CALL(sub_5a0010, p2, p3);
        uint32_t b = CALL(sub_5a0070, p1,
                                GAME_VAR(uint32_t, 0xa55044),
                                GAME_VAR(uint32_t, 0xa55048));
        return ((a & 0xffffu) | (b & 0xffffu)) & 0xffffu;
    }

    default:
        return 0;
    }
}
