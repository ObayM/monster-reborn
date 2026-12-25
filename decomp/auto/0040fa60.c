#include "../types/game_mouse.h"

/* asks the mouse's class for its two press states and stores them through the out pointers */
GAME_FN(0x40fa60, THISCALL, uint32_t, GameMouse_GetPresses, (GameMouse *self, uint8_t *out_first, uint8_t *out_second)) {
    uint32_t first = VCALL(self, MOUSE_IS_PRESSED2);
    *(volatile uint8_t *)(*(uint8_t * volatile *)(guest_frame() + 0x8)) = (uint8_t)first;

    uint32_t second = VCALL(self, MOUSE_IS_PRESSED1);
    *(volatile uint8_t *)(*(uint8_t * volatile *)(guest_frame() + 0xc)) = (uint8_t)second;
    return second;
}
