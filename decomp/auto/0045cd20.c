#include "../decomp.h"

/* returns 0 if the key (int at +4, char at +0) matches this's (int at +8, char at +4), else 1 */
GAME_FN(0x45cd20, THISCALL, uint32_t, Key_NotEqual_45cd20, (uint8_t *self, uint8_t *other)) {
    if (FIELD(int32_t, other, 4) == FIELD(int32_t, self, 8) && FIELD(uint8_t, other, 0) == FIELD(uint8_t, self, 4)) {
        return 0;
    }
    return 1;
}
