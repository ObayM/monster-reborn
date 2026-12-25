#include "../types/text_layout.h"

/* true while the layout's current reading position still has text */
GAME_FN(0x47be40, THISCALL, uint32_t, JapaneseText_HasMoreText, (uint8_t *self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    const char *rest = layout->current.text;
    return rest != NULL && *rest != '\0';
}
