#include "../decomp.h"

/* pumps the Windows message queue (blocking or polling per flags), runs the per-frame hook, returns byte at this+9 */
GAME_FN(0x493d50, THISCALL, uint8_t, MessagePump_493d50, (uint8_t *self)) {
    uint32_t msg[7];
    if (self[0x87] == 0) {
        while (WIN32(PeekMessageA, msg, 0, 0, 0, 1) != 0) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    } else {
        uint32_t r = WIN32(GetMessageA, msg, 0, 0, 0);
        if (r != 0 && r != 0xffffffffu) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    CALL(sub_4940d0);
    if (self[0x85] != 0) {
        while (self[0x80] != 0) {
            uint32_t r = WIN32(GetMessageA, msg, 0, 0, 0);
            if (r == 0 || r == 0xffffffffu) break;
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    return self[9];
}
