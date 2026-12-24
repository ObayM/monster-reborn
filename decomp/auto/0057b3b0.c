#include "../decomp.h"

/* Validates a packed row/column selector and checks the resulting grid entries */
GAME_FN(0x57b3b0, CDECLCALL, uint32_t, sub_57b3b0_57b3b0, (uint32_t unused_arg1, uint32_t arg2)) {
    uint32_t uVar4 = (arg2 >> 8) & 0xffu;
    uint32_t uVar6 = arg2 & 0xffu;
    uint32_t idx;
    uint32_t tableVal;
    uint32_t uVar1;
    uint8_t flags;

    if (uVar4 < 5u || uVar4 > 10u) {
        return 0;
    }

    idx = 0x90u * uVar4 + 0xd44u * (uVar6 & 1u);
    tableVal = FIELD(uint32_t, (void *)0x00a55d74u, idx) & 0xfffu;
    if (tableVal == 0) {
        return 0;
    }

    if (CALL_CDECL(0x598b50, uVar6, uVar4, (int32_t)tableVal) == 0) {
        return 0;
    }

    uVar1 = CALL_CDECL(0x56fb40, uVar6, uVar4);
    flags = FIELD(uint8_t, (void *)0x00a55e00u, idx);

    if ((flags & 2u) && (uint16_t)uVar1 == 0xffffu) {
        uint32_t count = 0;
        for (uint32_t outer = 0; outer < 2; outer++) {
            for (uint32_t inner = 0; inner < 5; inner++) {
                if (CALL_CDECL(0x56fc50, uVar6, uVar4, outer, inner) != 0) {
                    count++;
                }
            }
        }
        return (count > 1u) ? 1u : 0u;
    }

    for (uint32_t outer = 0; outer < 2; outer++) {
        for (uint32_t inner = 0; inner < 5; inner++) {
            uint16_t combo = (uint16_t)((inner << 8) | outer);
            if ((uint16_t)uVar1 != combo) {
                if (CALL_CDECL(0x56fc50, uVar6, uVar4, outer, inner) != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
