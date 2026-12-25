#include "../decomp.h"

/* forwards one argument to a thiscall method on a global object at DuelField_Instance + 0x1328 */
GAME_FN(0x44bad0, CDECLCALL, uint32_t, DuelField_AddOverlay, (uint32_t param))
{
    return CALL(Vector_PushSharedRef, (uint32_t)((uint8_t *)DuelField_Instance + 0x1328), param);
}
