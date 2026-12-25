#include "../decomp.h"

/* forwards to the tag matcher */
GAME_FN(0x45aa50, STDCALL, uint32_t, TextLayout_MatchTag, (char **text, const char *tag)) {
    return CALL(Parse_Match, text, tag);
}
