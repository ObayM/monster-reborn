#include "../decomp.h"

/* populates fields of an object from global/config words and clears bit 14 of a global state word */
GAME_FN(0x40ba60, THISCALL, uint32_t, sub_40ba60, (uint32_t param)) {
    uint32_t object_base = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t object = *(uint32_t *)(object_base + 0x133c);

    uint32_t b4 = (uint32_t)GAME_VAR(uint8_t, Event_Arg2) & 0x1f;
    uint32_t b6 = (uint32_t)GAME_VAR(uint8_t, Event_Arg3);
    uint32_t w0 = (uint32_t)GAME_VAR(uint16_t, Event_Current);
    uint32_t w2 = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);

    uint32_t ecx_val = (b6 << 5) | b4;
    uint32_t edx_val = param & 0xc000;

    *(uint32_t *)(object + 0x18) = w2;

    edx_val ^= (w0 >> 15) & 1;
    ecx_val <<= 1;
    *(uint16_t *)(object + 0x10) = (uint16_t)(ecx_val | edx_val);

    uint32_t state = GAME_VAR(uint32_t, Command_State);
    state &= 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = state;
    return state;
}
