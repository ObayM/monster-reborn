#include "../decomp.h"

/* clears two global variables */
GAME_FN(0x4a6360, CDECLCALL, uint32_t, DirectInput_ConstructHolder, (void)) {
    DirectInput_Owned = 0;
    DirectInput_Object = 0;
    return 0;
}
