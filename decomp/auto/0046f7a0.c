#include "../types/card_info.h"

/* refreshes the panel, runs the step at slot 0x1c, then draws the text */
GAME_FN(0x46f7a0, THISCALL, uint32_t, CardInfo_DrawParts, (CardInfo *self, uint32_t arg)) {
    VCALL(self, CARDINFO_REFRESH);
    VCALL(self, 0x1c, arg);
    return VCALL(self, CARDINFO_DRAW_TEXT, arg);
}
