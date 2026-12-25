#include "../decomp.h"

/* runs two subsystem init/update steps in order */
GAME_FN(0x47b570, CDECLCALL, uint32_t, sub_47b570, (void)) {
    CALL(sub_47b580, );
    return CALL(sub_47b780, );
}
