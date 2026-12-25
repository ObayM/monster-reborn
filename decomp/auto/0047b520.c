#include "../decomp.h"

/* switches everything to language i */
GAME_FN(0x47b520, CDECLCALL, void, SetLanguage_47b520, (uint32_t i))
{
    /* the original pops no arguments until the last call, and the depth shows in leftovers that get saved */
    uint8_t *name = GAME_VAR(uint8_t *, 0x5ec68c + i * 4);
    CALL(Language_Set, i);
    CALL(Locale_Configure, 0, name, i);
    CALL(SetFontNames_401f20, i, 0, name, i);
    CALL(SetTextStyle_47b7b0, i, i, 0, name, i);
    name = GAME_VAR(uint8_t *, 0x5ec68c + i * 4);
    GAME_VAR(uint8_t, 0x5f33f4) = 'e';
    GAME_VAR(uint8_t, 0x5f33f5) = name[0];
}
