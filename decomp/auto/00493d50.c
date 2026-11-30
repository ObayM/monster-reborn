#include "../decomp.h"

/* pumps the Windows message queue (blocking or polling per flags), runs the per-frame hook, returns byte at this+9 */
GAME_FN(0x493d50, THISCALL, uint32_t, MessagePump_493d50, (uint8_t *self)) {
    uint32_t msg[7];
    if (self[0x87] == 0) {
        while (CALL_STD(GAME_VAR(uint32_t, 0x5da258), msg, 0, 0, 0, 1) != 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da260), msg);
            CALL_STD(GAME_VAR(uint32_t, 0x5da25c), msg);
        }
    } else {
        uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da254), msg, 0, 0, 0);
        if (r != 0 && r != 0xffffffffu) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da260), msg);
            CALL_STD(GAME_VAR(uint32_t, 0x5da25c), msg);
        }
    }
    CALL_CDECL(0x4940d0);
    if (self[0x85] != 0) {
        while (self[0x80] != 0) {
            uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da254), msg, 0, 0, 0);
            if (r == 0 || r == 0xffffffffu) break;
            CALL_STD(GAME_VAR(uint32_t, 0x5da260), msg);
            CALL_STD(GAME_VAR(uint32_t, 0x5da25c), msg);
        }
    }
    return self[9];
}
