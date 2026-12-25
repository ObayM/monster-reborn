#include "../decomp.h"

/* zeroes two globals (a byte flag and a dword counter) */
GAME_FN(0x558b10, CDECLCALL, void, WipeCosines_ConstructGlobal, (void)) {
    Wipe_CosinesReady = 0;
    Wipe_CosinesObject = 0;
}
