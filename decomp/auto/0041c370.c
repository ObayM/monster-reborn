#include "../decomp.h"

/* returns the global value at Mouse_Object */
GAME_FN(0x41c370, CDECLCALL, uint32_t, Mouse_Get, (void)) {
    return (uint32_t)Mouse_Object;
}
