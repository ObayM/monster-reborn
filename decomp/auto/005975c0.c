#include "../decomp.h"

/* switch on an event code to perform a few state checks and updates */
GAME_FN(0x5975c0, CDECLCALL, uint16_t, sub_5975c0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    switch (p3) {
    case 0:
    case 5:
        if (CALL_CDECL(0x57e160, p1, GAME_VAR(uint32_t, 0xa54e5c) & 1u, p2, p3 + p4) != 0)
            return 8;
        return 0;

    case 0xb: {
        uint32_t elem = p4 + (p2 & 1u) * 0x351u;
        volatile uint16_t *rec = (volatile uint16_t *)(0xa56434u + elem * 4u);

        if ((int32_t)CALL_CDECL(0x57e0c0, (uint32_t)*rec & 0xfffu) <= 0)
            return 0;
        CALL_CDECL(0x45e240, 4u);
        if ((int32_t)CALL_CDECL(0x57e0c0, (uint32_t)*rec & 0xfffu) <= 1)
            return 0;
        if (CALL_CDECL(0x57e220, p1, p2, p4) != 0)
            return 8;
        return 0;
    }

    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf: {
        uint32_t a = CALL_CDECL(0x5a0010, p2, p3);
        uint32_t b = CALL_CDECL(0x5a0070, p1,
                                GAME_VAR(uint32_t, 0xa55044),
                                GAME_VAR(uint32_t, 0xa55048));
        return ((a & 0xffffu) | (b & 0xffffu)) & 0xffffu;
    }

    default:
        return 0;
    }
}
