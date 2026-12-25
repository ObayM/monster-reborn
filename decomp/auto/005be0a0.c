#include "../decomp.h"

/* copies the default player name into the save */
GAME_FN(0x5be0a0, CDECLCALL, uint32_t, Save_SetDefaultName, (void))
{
    return CALL(Crt_StrNCopy, ADDR(Save_Name), ADDR(Save_DefaultName), 8);
}
