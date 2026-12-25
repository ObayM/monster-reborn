#include <math.h>
#include "../decomp.h"

/* starts a move: how far it is to the target and in which direction */
GAME_FN(0x46ae10, THISCALL, void, CardTile_AimSpiral, (uint8_t *self))
{
    int dx = FIELD(int, self, 0x64) - FIELD(int, self, 0x5c), dy = FIELD(int, self, 0x68) - FIELD(int, self, 0x60);
    FIELD(double, self, 0x30) = atan2l(dy, dx);
    FIELD(int, self, 0x28) = (int)(int64_t)sqrtl(dx * dx + dy * dy);
    FIELD(int, self, 0x5c) = FIELD(int, self, 0x54);
    FIELD(int, self, 0x60) = FIELD(int, self, 0x58);
    FIELD(int, self, 0x80) = 0;
}
