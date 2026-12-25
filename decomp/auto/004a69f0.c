#include "../decomp.h"

/* clears a byte flag and a dword at fixed game globals */
GAME_FN(0x4a69f0, CDECLCALL, void, DirectSound_ConstructHolder, (void)) {
    DirectSound_Owned = 0;
    DirectSound_Object = 0;
}
