#include "../decomp.h"

/* the C library: exception data makes no sense, so the program ends */
GAME_FN(0x5c6f1b, CDECLCALL, uint32_t, Crt_Inconsistency, (void)) {
    if (Crt_InconsistencyHandler)
        CALL_CDECL(Crt_InconsistencyHandler);
    return CALL(Crt_Terminate);
}
