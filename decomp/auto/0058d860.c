#include "../decomp.h"

/* validates a record against a lookup table and posts an event if the table lookup fails */
GAME_FN(0x58d860, CDECLCALL, uint32_t, sub_58d860, (const uint8_t *param_1)) {
    uint32_t uVar4 = param_1[0x10];
    uint32_t ebx = param_1[0x11];
    uint32_t ret = 0;

    *(uint32_t *)((uint8_t *)guest_frame() + 0x10) = uVar4;

    if ((param_1[0x04] & 0x04) == 0) {
        uint16_t uVar1 = *(const uint16_t *)(param_1 + 0x02);
        uint32_t uVar5 = uVar1 & 1;
        uint32_t uVar6 = (uVar1 >> 1) & 0x1f;
        uint32_t entry = ((const uint32_t *)0xa55d74)[uVar6 * 0x24 + uVar5 * 0x351];

        if (((uint16_t)(entry & 0xfff) == *(const uint16_t *)param_1) &&
            uVar4 != uVar5 &&
            (uVar1 & 0xfc0) == 0x480) {
            int32_t r = (int32_t)CALL(FindTableEntry_56dc10, uVar4, ebx, uVar5, uVar6);
            if (r >= 0) {
                ret = (uint32_t)r;
            } else {
                uint32_t p3 = (ebx << 8) | (uVar4 & 0xff);
                uint32_t p2 = (uVar6 << 8) | (uVar1 & 1);
                ret = CALL(Event_Post_Flag, uVar1 & 1, p2, p3, 6);
            }
        }
    }
    return ret & 0xffff0000u;
}
