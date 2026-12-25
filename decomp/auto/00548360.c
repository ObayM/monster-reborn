#include "../types/pad.h"

GAME_FN(0x548360, THISCALL, uint8_t, DirectPad_IsReady, (struct DirectPad *pad))
{
    return pad->ready;
}
