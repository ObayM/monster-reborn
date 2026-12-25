#include "../pictures.h"

/* updates a selection index and dispatches several virtual calls */
GAME_FN(0x46f330, THISCALL, uint32_t, DeckCardInfo_DrawFrameRow, (uint8_t *self, uint32_t target, uint32_t flags)) {
    uint32_t index = 1;
    uint32_t source = FIELD(uint32_t, self, 0x240);
    CALL_THIS(VIRTUAL(source, 0), source, &index);
    CALL_THIS(VIRTUAL(self + 0x1f0, 8), self + 0x1f0, index, -1);
    FIELD(uint32_t *, self, 0x218)[index] = 0;
    return CALL_THIS(VIRTUAL(target, 0xc), target, FIELD(uint32_t *, self, 0x250)[index * 2 + 1], 0xb, flags, 0, 0, 0);
}
