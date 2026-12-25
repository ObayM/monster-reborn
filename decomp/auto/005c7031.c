#include "../decomp.h"

/* thin forwarder; passes its single argument plus two zeros to Crt_DoExit */
GAME_FN(0x5c7031, CDECLCALL, uint32_t, Crt_Exit, (uint32_t code)) {
    return CALL(Crt_DoExit, code, 0, 0);
}
