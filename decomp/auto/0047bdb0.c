#include "../pictures.h"

/* reads up to param_2 * 4 items from the stream at self-0x3c4 and hands each to the virtual handler */
GAME_FN(0x47bdb0, THISCALL, void, JapaneseText_AddText, (uint8_t *self, uint32_t param_2)) {
    uint32_t count = param_2 * 4;
    uint8_t *stream = self - 0x3c4;
    if (self[0xc] == 0) return;
    while (count != 0) {
        uint32_t r = CALL(TextParser_NextToken, stream, &param_2);
        if (r == 1) continue;
        if (r != 0) {
            self[0xc] = 0;
            return;
        }
        CALL_THIS(VIRTUAL(stream, 0x14), stream, FIELD(uint32_t, self, 4), param_2, FIELD(uint32_t *, self, 8)[1]);
        FIELD(uint32_t, self, 8) += 8;
        count--;
    }
}
