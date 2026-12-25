#include "../decomp.h"

/* increments a counter and retries a lookup until one succeeds */
GAME_FN(0x5cc5f4, CDECLCALL, uint32_t, Scan_SkipWhitespace, (uint32_t *param_1, uint32_t param_2)) {
    uint32_t uVar1;
    uint32_t iVar2;

    do {
        *param_1 = *param_1 + 1;
        uVar1 = CALL(Stream_GetByte, param_2);
        iVar2 = CALL(Flags_HasBit8, uVar1);
    } while (iVar2 != 0);
    return uVar1;
}
