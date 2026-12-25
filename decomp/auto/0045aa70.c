#include "../decomp.h"

/* forwards to the quoted-number parser */
GAME_FN(0x45aa70, STDCALL, uint32_t, TextLayout_ParseQuotedInt, (uint8_t **cursor, int32_t *value)) {
    return CALL(Parse_QuotedInt, cursor, value);
}
