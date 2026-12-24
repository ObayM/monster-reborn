#include "../decomp.h"

/* scales the new value using a table entry, then invokes a virtual callback */
GAME_FN(0x5c13f0, CDECLCALL, uint32_t, sub_5c13f0, (uint32_t *param_1)) {
    uint32_t obj = GAME_VAR(uint32_t, 0xa538ac);
    uint32_t input = *param_1;
    GAME_VAR(uint32_t, 0x5f0a28) = input;

    if (obj != 0) {
        uint32_t offset = (GAME_VAR(uint32_t, 0xa538a8) & 0x0fffffff) << 4;
        uint32_t table_val = *(const uint32_t *)((const uint8_t *)&GAME_VAR(uint32_t, 0x5f0a3c) + offset);
        uint32_t product1 = table_val * GAME_VAR(uint32_t, 0x5f0a24);
        int32_t quotient1 = (int32_t)product1 / 127;
        uint32_t product2 = (uint32_t)quotient1 * input;
        int32_t quotient2 = (int32_t)product2 / 127;

        int32_t value = quotient2;
        uint32_t vtable = *(volatile uint32_t *)obj;
        uint32_t helper_result = CALL_CDECL(0x5c0f40, &value);
        uint32_t this_addr = GAME_VAR(uint32_t, 0xa538ac);
        uint32_t callback = *(volatile uint32_t *)(vtable + 0x34);
        uint32_t result = CALL_THIS(callback, (void *)this_addr, helper_result);

        if (result != 0) {
            return 0;
        }
    }
    return 1;
}
