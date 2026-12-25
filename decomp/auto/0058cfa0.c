#include "../types/events.h"

/* Winged Kuriboh's effect: posts event 0x37 with its owner's player number in the message */
GAME_FN(0x58cfa0, THISCALL, uint32_t, Run_WingedKuriboh, (uint32_t self)) {
    Effect *effect = (Effect *)(uintptr_t)*(uint32_t *)((uint8_t *)guest_frame() + 4);
    uint32_t message = (self & 0xffff0000u) | effect->player << 15 | EVENT_END_BATTLE;
    return CALL(Event_Post, message, 1, 0, 0) & 0xffff0000u;
}
