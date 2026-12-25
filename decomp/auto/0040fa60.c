#include "../types/game_mouse.h"

/* asks the mouse's class for its two press states and stores them through the out pointers */
GAME_FN(0x40fa60, THISCALL, uint32_t, GameMouse_GetPresses, (GameMouse *self, uint8_t *out_first, uint8_t *out_second)) {
    uint32_t first = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x2c), self);
    *(volatile uint8_t *)(*(uint8_t * volatile *)((uint8_t *)guest_frame() + 0x8)) = (uint8_t)first;

    uint32_t second = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x28), self);
    *(volatile uint8_t *)(*(uint8_t * volatile *)((uint8_t *)guest_frame() + 0xc)) = (uint8_t)second;
    return second;
}
