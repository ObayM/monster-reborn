#include "../types/text_layout.h"

/* Lets go of the three word lists and resets the vtable. */
GAME_FN(0x563090, THISCALL, void, TextStyle_Destroy, (TextStyle *style)) {
    style->vtbl = ADDR(TextStyle_StaticVtable);
    CALL(Mem_Free, style->unknown_48.first);
    style->unknown_48.first = NULL;
    style->unknown_48.last = NULL;
    style->unknown_48.end = NULL;
    CALL(Mem_Free, style->unknown_38.first);
    style->unknown_38.first = NULL;
    style->unknown_38.last = NULL;
    style->unknown_38.end = NULL;
    CALL(Mem_Free, style->unknown_28.first);
    style->unknown_28.first = NULL;
    style->unknown_28.last = NULL;
    style->unknown_28.end = NULL;
}
