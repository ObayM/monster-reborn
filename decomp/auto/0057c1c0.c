#include "../decomp.h"

/* checks a record against a table entry selected by bits 8..15 and bit 0 of param_2 */
GAME_FN(0x57c1c0, CDECLCALL, uint32_t, sub_57c1c0_57c1c0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t uVar2 = (param_2 >> 8) & 0xff;
    if ((int32_t)uVar2 >= 5) {
        return 0;
    }
    uint32_t bit0 = param_2 & 1;
    uint32_t idx = uVar2 * 0x90 + bit0 * 0xd44;
    uint8_t *tbl = (uint8_t *)0xa55d74;
    if ((*(uint32_t *)(tbl + idx) & 0xfff) == 0) {
        return 0;
    }
    if ((*(uint8_t *)(tbl + idx + 6) & 2) == 0) {
        return 0;
    }
    if (*(uint16_t *)(param_1 + 8) != 0) {
        uint32_t val = *(uint16_t *)(tbl + idx) & 0xfff;
        uint16_t r = (uint16_t)CALL_CDECL(0x4026c0, val);
        if (r == *(uint16_t *)(param_1 + 8)) {
            return 1;
        }
    }
    return 0;
}
