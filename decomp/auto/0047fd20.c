#include "../pictures.h"

/* moves the pointer along its way (0x54 is the time, up to 0x5c); stops when somebody else moved it. 1 while it's still going */
#define MANAGER GAME_VAR(uint32_t, 0x5f33e0)
#define EASED(self, by, from) (((int)(FIELD(uint32_t, self, by) * GAME_VAR(uint32_t, 0xa52ee8 + (((int)(FIELD(uint32_t, self, 0x54) << 7) / 128 - 0x80) & 0x1ff) * 4)) >> 16) + FIELD(int, self, from))
GAME_FN(0x47fd20, THISCALL, uint8_t, MovePointer_47fd20, (uint8_t *self, uint8_t show))
{
    if (!FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f2fb8), 0x1068) || !self[0x40]) return 0;
    if (self[0x41]) {
        int x = EASED(self, 0x44, 0x4c), y = EASED(self, 0x48, 0x50), at_x, at_y;
        CALL_THIS(VIRTUAL(MANAGER, 4), MANAGER, &at_x, &at_y);
        if (at_x != x || at_y != y) { self[0x40] = 0; return 0; }
    }
    uint8_t going = FIELD(int, self, 0x54) != FIELD(int, self, 0x5c);
    if (going) CALL(NextFrame_5476f0, self + 0x54); else self[0x40] = 0;
    if (show) CALL_THIS(VIRTUAL(MANAGER, 0x1c), MANAGER, EASED(self, 0x44, 0x4c), EASED(self, 0x48, 0x50));
    return going;
}
