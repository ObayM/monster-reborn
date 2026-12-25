#include "../types/text_layout.h"

/* allocates a TextStyle and makes the caller-supplied holder its only shared user */
GAME_FN(0x47b840, STDCALL, uint32_t, JapaneseTextFactory_CreateStyle, (SharedRef *holder)) {
    TextStyle *style = (TextStyle *)CALL(Mem_Alloc, sizeof(TextStyle));
    if (style) {
        CALL(TextStyle_Init, style);
        style->vtbl = (ADDR(JapaneseTextFactory_Vtable) + 0x8);
        style->word_gap = 0;
        style->font = 2;
    }
    holder->obj = style;
    holder->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    holder->prev = holder;
    holder->next = holder;
    return (uint32_t)holder;
}
