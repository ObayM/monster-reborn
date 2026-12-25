#include "../decomp.h"

/* a fixed, very low volume */
GAME_FN(0x54bad0, CDECLCALL, uint32_t, NoMovie_GetVolume, (void)) {
    return 0xffffd8f0;
}
