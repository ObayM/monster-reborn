#include "../decomp.h"

/* registers the static destructor at Lan_DestroyNames via the runtime atexit helper */
GAME_FN(0x44b910, CDECLCALL, uint32_t, Lan_RegisterNamesDtor, (void)) {
    return CALL(Exit_Register, AT_Lan_DestroyNames);
}
