#include "../types/text_layout.h"

/* resumes parsing at the style's current position, then resets the word cursor to the words list */
GAME_FN(0x47bd70, THISCALL, uint32_t, JapaneseText_ArrangeRows, (uint8_t *self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    uint32_t position = CALL(TextStyle_GetPosition, &layout->start);
    CALL(Text_Set, layout, 1);
    CALL(Text_SkipTo, layout, position);
    uint32_t words_start = (uint32_t)(uintptr_t)layout->words.first;
    FIELD(uint32_t, self, 8) = words_start;
    FIELD(uint8_t, self, 0xc) = 1;
    return words_start;
}
