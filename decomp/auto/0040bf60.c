#include "../decomp.h"

/* periodically refreshes a field in the object at g_5f3280->0x133c, or clears a flag bit in g_a558ac when that field is zero */
GAME_FN(0x40bf60, CDECLCALL, void, Command_TutorialTimer, (void)) {
    uint32_t eax = Command_State;
    if ((eax & 0x7f) == 0) {
        uint32_t edx = Event_Arg2;
        uint32_t ecx = (eax + 1u) ^ eax;
        edx &= 0xffff;
        ecx &= 0x7f;
        eax ^= ecx;
        uint32_t root = (uint32_t)DuelField_Instance;
        Command_State = eax;
        edx <<= 16;
        uint32_t ax = Event_Arg1;
        edx += ax;
        uint32_t obj = *(uint32_t *)(root + 0x133c);
        *(uint32_t *)(obj + 0x1c) = edx;
        return;
    }
    uint32_t root = (uint32_t)DuelField_Instance;
    uint32_t obj = *(uint32_t *)(root + 0x133c);
    if (*(uint32_t *)(obj + 0x1c) == 0) {
        eax &= ~0x4000u;
        Command_State = eax;
    }
}
