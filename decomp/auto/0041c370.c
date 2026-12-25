#include "../decomp.h"

GAME_FN(0x41c370, CDECLCALL, uint32_t, Mouse_Get, (void)) {
    return (uint32_t)(uintptr_t)Mouse_Object;
}
