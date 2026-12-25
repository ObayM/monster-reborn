#include "../decomp.h"

/* advances the 7-bit state counter; when it wraps, updates the state word and notifies the object at 0x5f33f0 */
GAME_FN(0x404920, CDECLCALL, void, sub_404920, (uint32_t param)) {
    uint32_t v = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t a = GAME_VAR(uint32_t, Command_State);
    if ((a & 0x7f) == 0) {
        volatile uint32_t pad; /* keeps the frame 4 bytes deeper, matching the original's conditional push ebx */
        pad = 0;
        a ^= ((a + 1) ^ a) & 0x7f;
        GAME_VAR(uint32_t, Command_State) = a;
        if (param == 3) {
            CALL(sub_413a90, v);
        } else if ((GAME_VAR(uint8_t, Duel_Phase) & 0xe) == 6) {
            CALL(sub_413ac0);
        }
        {
            uint16_t w = (uint16_t)(((param & 7) << 1) | (GAME_VAR(uint16_t, Duel_Phase) & 0xfff1));
            GAME_VAR(uint16_t, Duel_Phase) = w;
        }
        CALL(sub_481230, GAME_VAR(uint32_t, 0x5f33f0), v, param);
        return;
    }
    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33f0);
        uint32_t *vtbl = (uint32_t *)GAME_VAR(uint32_t, obj);
        uint32_t r = CALL_THIS(vtbl[1], obj);
        if ((r & 0xff) == 0) {
            GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfff;
        }
    }
}
