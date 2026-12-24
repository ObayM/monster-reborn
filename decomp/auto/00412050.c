#include "../decomp.h"

/* makes the game object on the stack, runs its second method and destroys it. Its address ends up in globals,
 * so it sits where the original had it */
GAME_FN(0x412050, CDECLCALL, uint32_t, RunGame_412050, (void))
{
    uint32_t game = guest_frame() + 4;
    uint32_t *obj = (uint32_t *)CALL_THIS(0x40f670, game);
    obj[1] = CALL_CDECL(0x494680);
    CALL_THIS(FIELD(uint32_t, *obj, 4), obj);
    return CALL_THIS(0x410640, game);
}
