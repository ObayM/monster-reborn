#include "../decomp.h"

/* exception filter: only C++ exceptions, which end the program */
GAME_FN(0x5c68d7, CDECLCALL, uint32_t, TranslateFilter_5c68d7, (uint32_t **info))
{
    if (**info == 0xe06d7363) return CALL(terminate_5c6eba, info);
    return 0;
}
