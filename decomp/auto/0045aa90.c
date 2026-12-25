#include "../decomp.h"

/* forwards to the quoted-color parser */
GAME_FN(0x45aa90, STDCALL, uint32_t, TextLayout_ParseQuotedColor, (char **text, uint32_t *out)) {
    return CALL(Parse_QuotedColor, text, out);
}
