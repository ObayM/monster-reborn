#include "../decomp.h"

/* sets state 0x100 at +0x410, then runs a chain of init steps with the given argument */
GAME_FN(0x47f5c0, THISCALL, uint32_t, sub_47f5c0, (uint32_t self, uint32_t arg)) {
    FIELD(uint32_t, self, 0x410) = 0x100;
    CALL_THIS(0x47e1a0, self, 0x33);
    CALL_CDECL(0x45d040, 1);
    CALL_CDECL(0x45d170, arg, 1);
    CALL_THIS(0x47ebf0, self, arg);
    CALL_THIS(0x47ed50, self, arg);
    CALL_THIS(0x47e750, self, arg);
    return CALL_THIS(0x47f240, self, arg);
}
