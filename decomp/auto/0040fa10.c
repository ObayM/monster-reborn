#include "../decomp.h"

/* shifts previous/current values, bumps a counter, calls an update, and resets the counter if position fields changed */
GAME_FN(0x40fa10, THISCALL, uint32_t, GameMouse_Update, (uint8_t *self)) {
    uint32_t old24 = FIELD(uint32_t, self, 0x24);
    uint32_t a = FIELD(uint32_t, self, 0x14);
    uint32_t b = FIELD(uint32_t, self, 0x18);
    uint32_t c = FIELD(uint32_t, self, 0x10);
    uint32_t cnt = FIELD(uint32_t, self, 0x30);
    FIELD(uint32_t, self, 0x24) = FIELD(uint32_t, self, 0x2c);
    FIELD(uint8_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x28) = old24;
    FIELD(uint32_t, self, 0x30) = cnt + 1;
    CALL(MouseState_Update, self);
    if (a != FIELD(uint32_t, self, 0x14) || b != FIELD(uint32_t, self, 0x18) || c != FIELD(uint32_t, self, 0x10)) {
        FIELD(uint32_t, self, 0x30) = 0;
    }
    return 0;
}
