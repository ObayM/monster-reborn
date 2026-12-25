#include "../decomp.h"

GAME_FN(0x58cfa0, THISCALL, uint32_t, Run_WingedKuriboh, (uint32_t self)) {
    uint32_t arg = *(uint32_t *)((uint8_t *)guest_frame() + 4);
    uint16_t w = *(uint16_t *)(uintptr_t)(arg + 2u);
    uint32_t ecx = (self & 0xffff0000u) | (uint32_t)(uint16_t)((uint32_t)w << 15) | 0x37u;
    uint32_t result = CALL(Event_Post, ecx, 1u, 0u, 0u);
    return result & 0xffff0000u;
}
