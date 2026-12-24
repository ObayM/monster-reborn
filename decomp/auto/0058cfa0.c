#include "../decomp.h"

/* builds an event parameter from the high half of ECX and a word field of the stack argument, posts the event, and returns the high half of the result */
GAME_FN(0x58cfa0, THISCALL, uint32_t, Event_PostFromField_58cfa0, (uint32_t self)) {
    uint32_t arg = *(uint32_t *)((uint8_t *)guest_frame() + 4);
    uint16_t w = *(uint16_t *)(uintptr_t)(arg + 2u);
    uint32_t ecx = (self & 0xffff0000u) | (uint32_t)(uint16_t)((uint32_t)w << 15) | 0x37u;
    uint32_t result = CALL_CDECL(0x5b9170, ecx, 1u, 0u, 0u);
    return result & 0xffff0000u;
}
