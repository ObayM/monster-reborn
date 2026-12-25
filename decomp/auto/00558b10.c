#include "../decomp.h"

/* zeroes the ready flag and the object pointer */
GAME_FN(0x558b10, CDECLCALL, void, WipeCosines_ConstructGlobal, (void)) {
    Wipe_CosinesReady = 0;
    Wipe_CosinesObject = 0;
}
