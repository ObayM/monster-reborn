#include "../decomp.h"

/* updates field-tracking state and publishes the resulting action to the global output object */
GAME_FN(0x48d720, THISCALL, uint32_t, UpdateFieldAction_48d720, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t vptr = *(volatile uint32_t *)(self + 0x204);
    uint32_t method = *(volatile uint32_t *)((uint8_t *)(uintptr_t)vptr + 0x14);
    uint32_t result = CALL_THIS(method, self + 0x204);
    *(volatile uint32_t *)(self + 0xd0) = ((uint8_t)result == 0) ? 1u : 0u;

    if ((int32_t)*(volatile uint32_t *)(self + 0x220) < 4) {
        int32_t value;
        if (*(volatile uint8_t *)(self + 0xc4) == 0) {
            value = -1;
        } else {
            uint32_t inc = ((int32_t)*(volatile uint32_t *)(self + 0x21c) < 300) ? 1u : 0u;
            uint32_t base = *(volatile uint32_t *)(self + 0xbc);
            value = (int32_t)(inc + base * 2u);
        }
        *(volatile uint32_t *)(self + 0x220) = (uint32_t)value;
    }

    uint32_t ctx = GAME_VAR(uint32_t, Cursor_CardObject);
    if (ctx != 0) {
        if (*(volatile uint32_t *)(self + 0x1c) != 0) {
            uint32_t ret = CALL(GetField24_418b50, ctx, (uint16_t *)(frame + 0xc));
            uint16_t word = *(volatile uint16_t *)((uint8_t *)(uintptr_t)ret);
            *(volatile uint16_t *)(frame + 0xc) = word;
            uint32_t u = *(volatile uint32_t *)(frame + 0xc) & 0xffffu;
            uint32_t index = ((u >> 6) & 0xffu) + ((u >> 1) & 0x1fu) + ((u & 1u) << 4);
            uint32_t bits = *(volatile uint32_t *)(self + 0x1c);
            if (bits & (1u << (index & 31u))) {
                GAME_VAR(uint8_t, 0x5f2fe0) = 1;
                if (CALL(Input_HasConfirm) != 0) {
                    CALL(Dialog_SetAnswer, index);
                    *(volatile uint32_t *)(self + 0x1c) = 0;
                }
            }
        }
        if (*(volatile uint32_t *)(self + 0x18) != 0) {
            uint32_t ret = CALL(GetField24_418b50, ctx, (uint16_t *)(frame + 0xc));
            uint16_t word = *(volatile uint16_t *)((uint8_t *)(uintptr_t)ret);
            uint16_t diff = (uint16_t)(*(volatile uint16_t *)(self + 0x10) ^ word);
            if ((diff & 0x3fffu) == 0) {
                uint32_t output = GAME_VAR(uint32_t, Pointer_Object);
                GAME_VAR(uint8_t, 0x5f2fe0) = 1;
                uint32_t value = *(volatile uint32_t *)(self + 0x18);
                *(volatile uint32_t *)((uint8_t *)(uintptr_t)output + 0x108) = value;
                *(volatile uint8_t *)((uint8_t *)(uintptr_t)output + 0x10c) = 1;
                return output;
            }
        }
    }

    uint32_t output = GAME_VAR(uint32_t, Pointer_Object);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)output + 0x108) = 0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)output + 0x10c) = 1;
    return output;
}
