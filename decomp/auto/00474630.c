#include "../decomp.h"

/* counts up to 1; below that it also shows the first page (NoticeWindow_ShowButtons) and starts again */
GAME_FN(0x474630, THISCALL, int32_t, NoticeWindow_OnClosed, (uint8_t *self)) {
    int32_t n = FIELD(int32_t, self, 0xbc) + 1;
    if (n > 1) n = 1;
    FIELD(int32_t, self, 0xbc) = n;
    if (n < 1) {
        CALL(NoticeWindow_ShowButtons, self);
        FIELD(uint32_t, self, 0xc4) = 1;
        FIELD(uint32_t, self, 0xc0) = 0;
        n = 0;
    }
    FIELD(uint8_t, self, 4) = 0;
    return n;
}
