#include "../decomp.h"

/* looks up a value by two params, with a fallback path validated against a third param */
GAME_FN(0x5aece0, CDECLCALL, uint32_t, sub_5aece0, (uint32_t param1, uint32_t param2, uint32_t param3, int32_t param4)) {
    uint32_t flag = (param4 == 0) ? 1u : 0u;
    uint32_t uVar1 = CALL_CDECL(0x5ae9c0, param1, param2, flag);
    if (uVar1 != 0xffffffff) {
        return uVar1;
    }

    uint32_t uVar2 = CALL_CDECL(0x5aed60, param1, param2, flag);
    if (uVar2 != 0xffffffff) {
        uint32_t lo = uVar2 & 0xff;
        uint32_t hi = (uVar2 >> 8) & 0xff;
        uint32_t iVar2 = CALL_CDECL(0x56f690, lo, hi);
        uint32_t uVar3 = CALL_CDECL(0x4027b0, param3) & 0xffff;
        if ((int32_t)uVar3 > (int32_t)iVar2) {
            return uVar2;
        }
    }
    return 0xffffffff;
}
