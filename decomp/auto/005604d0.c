#include "../decomp.h"

/* steps *text past spaces, tabs and newlines; returns whether the end of the text was reached */
GAME_FN(0x5604d0, CDECLCALL, uint32_t, Parse_SkipSpace, (uint8_t **text))
{
    while (**text == '\n' || **text == '\r' || **text == ' ' || **text == '\t') ++*text;
    return !**text;
}
