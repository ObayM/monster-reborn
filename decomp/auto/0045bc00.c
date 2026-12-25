#include "../decomp.h"

/* The address of a text's user count, one byte in front of the text. */
GAME_FN(0x45bc00, STDCALL, int32_t, String_UsersByte, (char *text)) {
    return (int32_t)(text - 1);
}
