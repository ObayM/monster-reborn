#include "../types/pad.h"

GAME_FN(0x548350, THISCALL, uint32_t, DirectPad_GetButtonCount, (struct DirectPad *pad))
{
    return pad->button_count;
}
