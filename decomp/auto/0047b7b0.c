#include "../decomp.h"

/* puts the line-breaking rules for a language (0 has its own) into the pointer at 5f33d0 */
GAME_FN(0x47b7b0, CDECLCALL, void, SetTextStyle_47b7b0, (int32_t language))
{
    if (language < 0 || language > 5) return;
    uint32_t *style = (uint32_t *)CALL_CDECL(0x54a1d0, 4);
    if (style) *style = language ? 0x5db9d4 : 0x5dba18;
    CALL_THIS(FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f33d0), 4), 0x5f33d0);
    if (!style) return;
    GAME_VAR(uint32_t *, 0x5f33d4) = style;
    GAME_VAR(uint32_t, 0x5f33dc) = 0x5f33d0;
    GAME_VAR(uint32_t, 0x5f33d8) = 0x5f33d0;
}
