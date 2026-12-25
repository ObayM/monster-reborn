#include "../decomp.h"

/* returns the game global stored at Registry_Instance */
GAME_FN(0x470e30, CDECLCALL, uint32_t, Registry_Get, (void)) {
    return (uint32_t)Registry_Instance;
}
