#include "../decomp.h"

/* state-machine step on globals at Duel_ListState..Menu_Serial; dispatches on the state byte at 0xa57809 */
GAME_FN(0x59fd60, CDECLCALL, void, sub_59fd60, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t state = (GAME_VAR(uint32_t, Menu_Cursor) & 0xffff) >> 8;
    uint32_t key;
    if (state == 0) {
        uint32_t a = (GAME_VAR(uint16_t, Menu_Place) >> 8) & 1;
        uint32_t b = GAME_VAR(uint32_t, Menu_Index) & 0xff;
        uint32_t r = CALL(sub_5796c0, a, b, p1) & 0xff;
        uint32_t lo = GAME_VAR(uint8_t, Menu_Index);
        uint32_t t = (GAME_VAR(uint32_t, Menu_Cursor) & 0xff00) + 0x100;
        t ^= GAME_VAR(uint8_t, Menu_Cursor);
        GAME_VAR(uint16_t, Menu_Index) = (uint16_t)((r << 8) | lo);
        GAME_VAR(uint16_t, Menu_Cursor) = (uint16_t)t;
        return;
    }
    if (state == 1) {
        uint32_t t = (GAME_VAR(uint32_t, Menu_Cursor) & 0xff00) + 0x100;
        t ^= GAME_VAR(uint8_t, Menu_Cursor);
        GAME_VAR(uint16_t, Menu_Cursor) = (uint16_t)t;
        return;
    }
    if (p1 != 0) {
        uint32_t b = GAME_VAR(uint8_t, Menu_Serial);
        key = ((((uint32_t)(GAME_VAR(uint16_t, Menu_Place) & 0xff00) << 15) |
                (GAME_VAR(uint32_t, Menu_Index) & 0x1f00)) << 8) |
              GAME_VAR(uint16_t, Menu_Card);
        if (p2 != 0) {
            CALL(Chain_AddInResponse, key, b, p3, 1);
            GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
            return;
        }
        if (p3 != 0) {
            CALL(Effect_QueueInResponse, key, b, 1);
            GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
            return;
        }
        CALL(Effect_QueueAlways, key, b);
    }
    GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
}
