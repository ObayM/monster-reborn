#include "../decomp.h"

/* runs two subsystem init/update steps in order */
GAME_FN(0x47b570, CDECLCALL, uint32_t, sub_47b570_47b570, (void)) {
    CALL_CDECL(0x47b580, );
    return CALL_CDECL(0x47b780, );
}
