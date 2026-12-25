#include "../types/text_layout.h"

/* reads up to tokens * 4 items from the stream and hands each to the layout's handler; the first error stops parsing */
GAME_FN(0x47bdb0, THISCALL, void, JapaneseText_AddText, (uint8_t *self, uint32_t tokens)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    uint32_t count = tokens * 4;
    if (FIELD(uint8_t, self, 0xc) == 0) return;
    /* the parameter's slot is reused for each token that TextParser_NextToken writes */
    while (count != 0) {
        uint32_t result = CALL(TextParser_NextToken, layout, &tokens);
        if (result == 1) continue;
        if (result != 0) {
            FIELD(uint8_t, self, 0xc) = 0;
            return;
        }
        VCALL(layout, 0x14, layout->current_slot, tokens, FIELD(uint32_t *, self, 8)[1]);
        FIELD(uint32_t, self, 8) += 8;
        count--;
    }
}
