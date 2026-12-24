#include "../decomp.h"

/* small state machine: state 0 copies init data, state 1 ticks, state 2 fires event 0xf042; always returns 1 */
GAME_FN(0x5b9bf0, CDECLCALL, uint32_t, sub_5b9bf0, (void)) {
    uint32_t state = GAME_VAR(uint32_t, 0xa58294) & 0xffu;
    if (state == 0) {
        CALL_CDECL(0x5bde10, 0xa550a0, 0xa5828c, 8);
        uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
        uint32_t ecx = GAME_VAR(uint32_t, 0xa58294);
        v = (v & 0xffffff80u) | 0x4000u;
        GAME_VAR(uint32_t, 0xa558ac) = v;
        uint32_t al = GAME_VAR(uint32_t, 0xa58294) & 0xffu;
        ecx += 1;
        ecx = (ecx & 0xffffff00u) | ((ecx & 0xffu) ^ al);
        ecx &= 0xffu;
        GAME_VAR(uint32_t, 0xa58294) ^= ecx;
    } else if (state != 1) {
        if (state == 2) goto fire;
        return 1;
    }
    CALL_CDECL(0x5b9470);
    if ((GAME_VAR(uint32_t, 0xa558ac) & 0x4000u) != 0)
        return 1;
    {
        uint32_t edx = GAME_VAR(uint32_t, 0xa58294);
        uint32_t al = GAME_VAR(uint32_t, 0xa58294) & 0xffu;
        edx += 1;
        edx = (edx & 0xffffff00u) | ((edx & 0xffu) ^ al);
        edx &= 0xffu;
        GAME_VAR(uint32_t, 0xa58294) ^= edx;
    }
fire:
    CALL_CDECL(0x5bd050, 0xf042, 0, 0, 0);
    {
        uint32_t v = GAME_VAR(uint32_t, 0xa58260);
        v &= 0xffffff7fu;
        GAME_VAR(uint32_t, 0xa58260) = v;
    }
    return 1;
}
