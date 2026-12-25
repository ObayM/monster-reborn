#include "../decomp.h"

/* clears the global sound object and its owned flag */
GAME_FN(0x4a69f0, CDECLCALL, void, DirectSound_ConstructHolder, (void)) {
    DirectSound_Owned = 0;
    DirectSound_Object = 0;
}
