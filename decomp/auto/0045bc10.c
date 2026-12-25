#include "../decomp.h"

/* Frees the text buffer; the second argument is unused. */
GAME_FN(0x45bc10, STDCALL, uint32_t, String_FreeBuffer, (void *text, uint32_t unused)) {
    (void)unused;
    return CALL(Mem_Free, text);
}
