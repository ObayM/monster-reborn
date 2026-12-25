#include "../types/mouse.h"

/* mouse message handler: keeps the current button state in the Mouse fields */
GAME_FN(0x54b030, THISCALL, uint32_t, Mouse_TrackButtons, (Mouse *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    switch (msg) {
    case 0x200:
        self->left = wparam & 1;
        self->right = (wparam >> 1) & 1;
        break;
    case 0x201:
        self->left = 1;
        return 0;
    case 0x202:
        self->left = 0;
        return 0;
    case 0x204:
        self->right = 1;
        return 0;
    case 0x205:
        self->right = 0;
        return 0;
    }
    return 0;
}
