#include "../decomp.h"

GAME_FN(0x5bccc0, CDECLCALL, void, Question_Start, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Question_State) & 0x1fc;
    uint8_t cl = GAME_VAR(uint8_t, Duel_Seats);
    uint8_t lo = (uint8_t)v | 2;
    uint16_t buf[9];
    GAME_VAR(uint16_t, Question_State) = (uint16_t)((v & 0xffff) | 2);
    if ((((uint32_t)(uint8_t)~cl & 1) ^ (((uint32_t)lo >> 2) & 1)) & 0xffff)
        return;
    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x10) == 0)
        return;
    {
        uint32_t w = GAME_VAR(uint32_t, Question_State);
        if ((w & 0x1f8) == 0x18)
            return;
        buf[0] = (uint16_t)((w >> 3) & 0x3f);
    }
    CALL(MemCopy, (uint8_t *)buf + 2, 0xa57812, 0x10);
    CALL(Net_Send, 0xf0a1, (uint32_t)(uintptr_t)buf, 0x12);
    {
        uint32_t f = GAME_VAR(uint32_t, Pending_Questions);
        f &= ~0x4000u;
        GAME_VAR(uint8_t, Question_State) |= 1;
        GAME_VAR(uint32_t, Pending_Questions) = f;
    }
}
