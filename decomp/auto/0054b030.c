#include "../decomp.h"

/* mouse message handler: tracks button state flags at +4 and +5 (WM_MOUSEMOVE/LBUTTON/RBUTTON) */
GAME_FN(0x54b030, THISCALL, uint32_t, Mouse_OnMessage_54b030, (uint8_t *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    switch (msg) {
    case 0x200:
        FIELD(uint8_t, self, 5) = (uint8_t)(wparam & 1);
        FIELD(uint8_t, self, 4) = (uint8_t)((wparam >> 1) & 1);
        break;
    case 0x201:
        FIELD(uint8_t, self, 5) = 1;
        return 0;
    case 0x202:
        FIELD(uint8_t, self, 5) = 0;
        return 0;
    case 0x204:
        FIELD(uint8_t, self, 4) = 1;
        return 0;
    case 0x205:
        FIELD(uint8_t, self, 4) = 0;
        return 0;
    }
    return 0;
}
