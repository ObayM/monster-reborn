#include "../decomp.h"

/* stores a length and NUL-terminates the string buffer at that position */
GAME_FN(0x402960, THISCALL, void, String_SetLength, (int this, int len))
{
    *(int *)(this + 0x8) = len;
    *(char *)(*(int *)(this + 0x4) + len) = 0;
}
