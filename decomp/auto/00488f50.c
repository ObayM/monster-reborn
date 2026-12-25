#include "../decomp.h"

/* handles input keys to adjust the selection value at +0x20 and applies it via TitleScreen_MoveCursorToItem */
static int Key_Check_488f50(uint32_t self, uint32_t k) {
    return (uint8_t)CALL(Keys_IsPressed, FIELD(uint32_t, self, 0xc) + 0x410, k);
}

GAME_FN(0x488f50, THISCALL, void, TitleScreen_HandleArrowKeys, (uint32_t self)) {
    int32_t v;
    uint32_t type;

    if (!Key_Check_488f50(self, 1) && !Key_Check_488f50(self, 2) &&
        !Key_Check_488f50(self, 4) && !Key_Check_488f50(self, 3)) {
        if (FIELD(int32_t, self, 0x20) >= 0) return;
        if (!Key_Check_488f50(self, 6)) return;
    }
    type = FIELD(uint32_t, self, 0x10);
    if (type == 2 || type == 3) {
        v = FIELD(int32_t, self, 0x20);
        if (type != 2) v -= 5;
        if (Key_Check_488f50(self, 1)) {
            v--;
        } else if (Key_Check_488f50(self, 2)) {
            v += (v < 4);
        }
        if (v < 0) v = 0;
        CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), v);
        return;
    }
    if (type == 8) {
        v = FIELD(int32_t, self, 0x20);
        if (Key_Check_488f50(self, 1) || Key_Check_488f50(self, 3)) {
            v -= (v > 0);
            if (v == 7) {
                if ((int32_t)CALL(Trunk_HasOlderCards) == 0) {
                    CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), 6);
                    return;
                }
                CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), v);
                return;
            }
        } else {
            if (Key_Check_488f50(self, 2) || Key_Check_488f50(self, 4)) {
                v += (v < 9);
                if (v == 7) {
                    if ((int32_t)CALL(Trunk_HasOlderCards) == 0) v++;
                }
            }
        }
        if (v < 0) {
            CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), 9);
            return;
        }
        CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), v);
        return;
    }
    if (type == 4) {
        v = FIELD(int32_t, self, 0x20);
        if (Key_Check_488f50(self, 3)) {
            CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), 0);
            return;
        }
        if (Key_Check_488f50(self, 4)) {
            CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), 1);
            return;
        }
        if (v < 0) v = 10;
        CALL(TitleScreen_MoveCursorToItem, self, FIELD(uint32_t, self, 0x10), v);
        return;
    }
}
