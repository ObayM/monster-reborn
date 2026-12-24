#include "../decomp.h"

/* skips white space; is that the end of the text */
GAME_FN(0x5604d0, CDECLCALL, uint32_t, SkipSpace_5604d0, (uint8_t **text))
{
    while (**text == '\n' || **text == '\r' || **text == ' ' || **text == '\t') ++*text;
    return !**text;
}
