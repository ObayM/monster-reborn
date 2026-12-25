#include "../decomp.h"

GAME_FN(0x44b8e0, CDECLCALL, uint32_t, Lan_InitNames, (void)) {
    CALL(Lan_ConstructNames);
    return CALL(Lan_RegisterNamesDtor);
}
