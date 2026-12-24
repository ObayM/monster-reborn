#include "../decomp.h"

/* the runtime's: drops zeros at the end of a number's decimals */
GAME_FN(0x5c7457, CDECLCALL, void, CropZeros_5c7457, (char *text))
{
    char point = GAME_VAR(char, 0x5f11f8), *end;
    while (*text && *text != point) text++;
    if (!*text++) return;
    while (*text && *text != 'e' && *text != 'E') text++;
    end = text;
    do text--; while (*text == '0');
    if (*text == point) text--;
    do *++text = *end; while (*end++);
}
