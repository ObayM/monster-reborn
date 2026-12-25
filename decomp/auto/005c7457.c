#include "../decomp.h"

/* the runtime's: drops zeros at the end of a number's decimals */
GAME_FN(0x5c7457, CDECLCALL, void, Crt_CropZeros, (char *text))
{
    char point = GAME_VAR(char, ADDR(Locale_DecimalPoint));
    while (*text && *text != point) text++;
    if (!*text) return;
    text++;
    while (*text && *text != 'e' && *text != 'E') text++;
    char *end = text;
    do text--; while (*text == '0');
    if (*text == point) text--;
    do *++text = *end; while (*end++);
}
