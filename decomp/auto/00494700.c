#include "../decomp.h"

/* waits for pending work to drain: notifies each registered entry, then polls until idle and releases the held object */
GAME_FN(0x494700, CDECLCALL, void, sub_494700, (void)) {
    uint32_t it;
    uint32_t p;
    uint32_t cur;
    uint32_t sub;
    uint8_t flag;

    CALL(CriticalSection_Enter, 0x5f34a8);
    it = GAME_VAR(uint32_t, 0x5f34cc);
    while (it != GAME_VAR(uint32_t, 0x5f34d0)) {
        p = FIELD(uint32_t, FIELD(uint32_t, it, 4), 0);
        sub = p ? p + 4 : 0;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 0x18), sub);
        it += 8;
    }
    CALL(CriticalSection_Leave, 0x5f34a8);
    for (;;) {
        uint32_t held = GAME_VAR(uint32_t, 0x5f352c);
        int32_t n = (int32_t)CALL(sub_4942a0);
        if (n <= (int32_t)((held != 0) + 1))
            break;
        CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), 100);
    }
    cur = GAME_VAR(uint32_t, 0x5f352c);
    if (cur != 0) {
        flag = GAME_VAR(uint8_t, 0x5f3528);
        GAME_VAR(uint8_t, 0x5f3528) = 0;
        GAME_VAR(uint32_t, 0x5f352c) = 0;
        if (flag != 0) {
            uint32_t vt = FIELD(uint32_t, cur, 4);
            CALL_THIS(FIELD(uint32_t, vt, 0x20), cur + 4, 1);
        }
    }
}
