#include "../decomp.h"

/* puts 5ca1e5 in as the unhandled exception filter and keeps the old one */
GAME_FN(0x5ca22b, CDECLCALL, void, SetExceptionFilter_5ca22b, (void))
{
    GAME_VAR(uint32_t, 0xa53b44) = CALL_STD(GAME_VAR(uint32_t, 0x5da0f8), AT_CxxUnhandledExceptionFilter_5ca1e5);
}
