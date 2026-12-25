#include "../decomp.h"

/* registers Lan_DestroyNames to run when the program ends */
GAME_FN(0x44b910, CDECLCALL, uint32_t, Lan_RegisterNamesDtor, (void)) {
    return CALL(Exit_Register, AT_Lan_DestroyNames);
}
