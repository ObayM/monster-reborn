#include "../decomp.h"

/* puts 5ca1e5 in as the unhandled exception filter and keeps the old one */
GAME_FN(0x5ca22b, CDECLCALL, void, Crt_SetExceptionFilter, (void))
{
    Crt_OldExceptionFilter = WIN32(SetUnhandledExceptionFilter, AT_Crt_CxxUnhandledExceptionFilter);
}
