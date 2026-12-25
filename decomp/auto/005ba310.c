#include "../decomp.h"

/* to the chain, or to the effects that wait to start one */
GAME_FN(0x5ba310, CDECLCALL, void, Chain_Add, (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    if ((arg2 & 0xffff) == 0)
        return;

    uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
    if ((al & 0x10) != 0 && ((((uint8_t)~GAME_VAR(uint8_t, Duel_Seats)) ^ al) & 1) == 0) {
        uint16_t buf[6];
        buf[0] = (uint16_t)arg1;
        buf[1] = (uint16_t)arg2;
        buf[2] = (uint16_t)(arg2 >> 16);
        buf[3] = (uint16_t)arg4;
        buf[4] = (uint16_t)(arg4 >> 16);
        buf[5] = (uint16_t)arg3;
        CALL(Net_Send, 0xf072, (uint32_t)(uintptr_t)buf, 0xc);
        return;
    }

    uint8_t *p;
    if (arg1 != 0) {
        uint32_t idx = GAME_VAR(uint32_t, Chain_Count) & 0xffff;
        p = (uint8_t *)(Chain_Links + idx * 20u);
    } else {
        uint32_t idx = GAME_VAR(uint32_t, Waiting_Count) & 0xffff;
        p = (uint8_t *)(Waiting_Effects + idx * 20u);
    }

    CALL(MemZero, (uint32_t)(uintptr_t)p, 0x14);

    FIELD(uint16_t, p, 0) = (uint16_t)arg2;

    uint32_t ecx = (((arg2 >> 24) & 1) << 2) | ((arg2 >> 21) & 3);
    ecx = (ecx << 6) | ((arg2 >> 25) & 0x3f);
    ecx = (ecx << 5) | ((arg2 >> 16) & 0x1f);

    uint32_t old2 = FIELD(uint16_t, p, 2);
    uint32_t edx = ((arg2 >> 31) ^ (old2 & 1)) & 1;
    edx ^= old2;
    edx &= 0x8001;
    ecx = (ecx << 1) | edx;
    FIELD(uint16_t, p, 2) = (uint16_t)ecx;

    uint32_t f4 = FIELD(uint16_t, p, 4);
    f4 = ((arg3 & 0xff) << 5) | (f4 & 0xe01f);
    FIELD(uint16_t, p, 4) = (uint16_t)f4;

    FIELD(uint16_t, p, 0x10) = (uint16_t)arg4;
    FIELD(uint16_t, p, 0x12) = (uint16_t)(arg4 >> 16);

    if (arg1 != 0)
        GAME_VAR(uint16_t, Chain_Count) = (uint16_t)(GAME_VAR(uint16_t, Chain_Count) + 1);
    else
        GAME_VAR(uint16_t, Waiting_Count) = (uint16_t)(GAME_VAR(uint16_t, Waiting_Count) + 1);

    uint16_t v = FIELD(uint16_t, p, 2);
    if ((uint32_t)(v & 0x3e) <= 0x14 && (v & 0x3000) == 0) {
        CALL(Place_ChangeFlag, v & 1, (v >> 1) & 0x1f, 1, 1);
    }
}
