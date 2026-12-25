#include "../decomp.h"

/* puts the line-breaking rules for a language (0 has its own) into the pointer at 5f33d0 */
GAME_FN(0x47b7b0, CDECLCALL, void, TextLayoutFactory_SetLanguage, (int32_t language))
{
    if (language < 0 || language > 5) return;
    uint32_t *style = (uint32_t *)CALL(Mem_Alloc, 4);
    if (style) *style = language ? ADDR(TextLayoutFactory_Vtable) : ADDR(JapaneseTextFactory_Vtable);
    CALL_THIS(FIELD(uint32_t, TextLayout_FactoryRef, 4), ADDR(TextLayout_FactoryRef));
    if (!style) return;
    GAME_VAR(uint32_t *, ADDR(TextLayout_Factory)) = style;
    GAME_VAR(uint32_t, 0x5f33dc) = ADDR(TextLayout_FactoryRef);
    GAME_VAR(uint32_t, 0x5f33d8) = ADDR(TextLayout_FactoryRef);
}
