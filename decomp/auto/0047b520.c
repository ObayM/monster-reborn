#include "../decomp.h"

/* switches everything to language i */
GAME_FN(0x47b520, CDECLCALL, void, Language_Apply, (uint32_t i))
{
    /* the original pops no arguments until the last call, and the depth shows in leftovers that get saved */
    char *name = (char *)Language_Names[i];
    CALL(Language_Set, i);
    CALL(Locale_Configure, 0, name, i);
    CALL(DataFile_SetLanguageNames, i, 0, name, i);
    CALL(TextLayoutFactory_SetLanguage, i, i, 0, name, i);
    name = (char *)Language_Names[i];   /* the calls may have changed the table */
    Language_FallbackLetter = 'e';
    Language_Letter = name[0];
}
