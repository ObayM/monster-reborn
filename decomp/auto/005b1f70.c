#include "../decomp.h"

static uint16_t LookupLimit_5b1f70(uint32_t side) {
    return *(volatile uint16_t *)(0x00a55d64u + side * 0xd44u);
}

/* validates an index against one side's table, retrying with the alternate side */
GAME_FN(0x5b1f70, CDECLCALL, uint32_t, sub_5b1f70, (uint32_t arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *obj = (uint8_t *)(uintptr_t)arg;
    int32_t value;
    uint32_t side;
    uint32_t limit_a;
    uint32_t limit_b;

    CALL_CDECL(0x5aff10,
               1u - (((volatile uint8_t *)obj)[2] & 1u),
               (uint32_t)(uintptr_t)(frame + 0x10),
               (uint32_t)(uintptr_t)(frame + 0x08),
               1u);

    value = *(volatile int32_t *)(frame + 0x10);
    if (value > -1) {
        side = ((volatile uint8_t *)obj)[2] & 1u;
        limit_a = LookupLimit_5b1f70(side);
        if (value < (int32_t)limit_a) {
            limit_b = LookupLimit_5b1f70(side ^ 1u);
            if (value >= (int32_t)limit_b) {
                return 1u;
            }
            if (value >= 0x5dc &&
                ((int32_t)limit_b - value) < (int32_t)limit_a) {
                return 1u;
            }
        }
    }

    side = ((volatile uint8_t *)obj)[2] & 1u;
    CALL_CDECL(0x5aff10,
               side,
               (uint32_t)(uintptr_t)(frame + 0x10),
               (uint32_t)(uintptr_t)(frame + 0x08),
               1u);

    value = *(volatile int32_t *)(frame + 0x10);
    if (value > -1) {
        side = ((volatile uint8_t *)obj)[2] & 1u;
        limit_a = LookupLimit_5b1f70(side);
        if (value < (int32_t)limit_a) {
            limit_b = LookupLimit_5b1f70(side ^ 1u);
            if (value >= (int32_t)limit_b) {
                return 1u;
            }
        }
    }

    return 0u;
}
