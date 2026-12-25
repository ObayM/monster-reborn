#include "../decomp.h"

/* periodically refreshes a field in the object at g_5f3280->0x133c, or clears a flag bit in g_a558ac when that field is zero */
GAME_FN(0x40bf60, CDECLCALL, void, sub_40bf60, (void)) {
    uint32_t eax = GAME_VAR(uint32_t, Command_State);
    if ((eax & 0x7f) == 0) {
        uint32_t edx = GAME_VAR(uint32_t, Event_Arg2);
        uint32_t ecx = (eax + 1u) ^ eax;
        edx &= 0xffff;
        ecx &= 0x7f;
        eax ^= ecx;
        uint32_t root = GAME_VAR(uint32_t, 0x5f3280);
        GAME_VAR(uint32_t, Command_State) = eax;
        edx <<= 16;
        uint32_t ax = GAME_VAR(uint16_t, Event_Arg1);
        edx += ax;
        uint32_t obj = *(uint32_t *)(root + 0x133c);
        *(uint32_t *)(obj + 0x1c) = edx;
        return;
    }
    uint32_t root = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t obj = *(uint32_t *)(root + 0x133c);
    if (*(uint32_t *)(obj + 0x1c) == 0) {
        eax &= ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = eax;
    }
}
