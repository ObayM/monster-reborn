#include "../decomp.h"

/* thin forwarder; passes its single argument plus two zeros to sub_5c7053 */
GAME_FN(0x5c7031, CDECLCALL, uint32_t, sub_5c7031, (uint32_t param_1)) {
    return CALL_CDECL(0x5c7053, param_1, 0, 0);
}
