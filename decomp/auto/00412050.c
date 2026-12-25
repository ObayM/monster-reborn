#include "../decomp.h"

/* makes the game object on the stack, runs its second method and destroys it. Its address ends up in globals,
 * so it sits where the original had it */
GAME_FN(0x412050, CDECLCALL, uint32_t, App_RunGame, (void))
{
    uint32_t game = guest_frame() + 4;
    uint32_t *obj = (uint32_t *)CALL(Game_Construct, game);
    obj[1] = CALL(ThreadTable_GetApp);
    CALL_THIS(FIELD(uint32_t, *obj, 4), obj);
    return CALL(Game_Destruct, game);
}
