#include "../decomp.h"

/* counts matching entries in the two-player per-position table (other player all slots, own player excluding current position) */
GAME_FN(0x56aa70, CDECLCALL, int32_t, sub_56aa70, (uint32_t param_1, uint32_t param_2)) {
    uint32_t idx = (param_1 & 1) * 0xd44 + param_2 * 0x90;
    uint16_t uVar1 = *(uint16_t *)(uintptr_t)(0xa55d74 + idx);
    uint8_t cflag = *(uint8_t *)(uintptr_t)(0xa55d7a + idx);

    uVar1 &= 0xfff;
    if ((cflag & 2) == 0) return 0;
    if (uVar1 == 0) return 0;

    int32_t count = 0;
    for (uint32_t outer = 0; outer < 2; outer++) {
        for (uint32_t pos = 0; pos < 5; pos++) {
            uint32_t uVar4;
            int doCheck;
            if (outer == 0) {
                uVar4 = 1 - param_1;
                doCheck = (param_1 == uVar4);
            } else {
                uVar4 = param_1;
                doCheck = 1;
            }
            if (doCheck && param_2 == pos) continue;

            uint32_t innerIdx = pos * 0x90 + (uVar4 & 1) * 0xd44;
            uint16_t uVar3 = *(uint16_t *)(uintptr_t)(0xa55d74 + innerIdx) & 0xfff;
            if (uVar3 != 0 && (*(uint8_t *)(uintptr_t)(0xa55d7a + innerIdx) & 2) != 0) {
                if (CALL(Card_Compatible, (uint32_t)uVar3, (uint32_t)uVar1) != 0)
                    count++;
            }
        }
    }
    return count;
}
