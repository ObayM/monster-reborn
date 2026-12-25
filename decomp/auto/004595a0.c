#include "../types/text_layout.h"

/* 1 if the current style still has text left to lay out */
GAME_FN(0x4595a0, THISCALL, uint32_t, TextLayout_HasMoreText, (TextLayout *self)) {
    const char *text = self->current.text;
    if (text != NULL && *text != '\0') {
        return 1;
    }
    return 0;
}
