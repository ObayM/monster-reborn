#include "../decomp.h"

/* switches everything to language i */
GAME_FN(0x47b520, CDECLCALL, void, Language_Apply, (uint32_t i))
{
    /* the original pops no arguments until the last call, and the depth shows in leftovers that get saved */
    uint8_t *name = GAME_VAR(uint8_t *, ADDR(Language_Names) + i * 4);
    CALL(Language_Set, i);
    CALL(Locale_Configure, 0, name, i);
    CALL(DataFile_SetLanguageNames, i, 0, name, i);
    CALL(TextLayoutFactory_SetLanguage, i, i, 0, name, i);
    name = GAME_VAR(uint8_t *, ADDR(Language_Names) + i * 4);
    Language_FallbackLetter = 'e';
    Language_Letter = name[0];
}
