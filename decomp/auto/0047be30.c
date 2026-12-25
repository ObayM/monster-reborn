#include "../types/text_layout.h"

/* returns the words vector of the layout this belongs to */
GAME_FN(0x47be30, THISCALL, uint32_t, JapaneseText_GetWords, (uint32_t self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    return (uint32_t)(uintptr_t)&layout->words;
}
