#include "../decomp.h"

/* looks up a state and posts an event with packed argument bits when the lookup succeeds */
GAME_FN(0x575900, CDECLCALL, void, sub_575900, (uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t r0;
    uint32_t u;
    uint32_t r;
    uint32_t base;
    uint32_t t;
    uint32_t p2;
    uint32_t p3;

    r0 = CALL(sub_568ad0, arg1, arg2);
    if ((int32_t)r0 < 0) {
        return;
    }
    u = CALL(Card_GetMappedValue, arg2);
    r = CALL(Card_IsFusion, u);
    base = (r != 0) ? 0xcu : 0xdu;
    t = ((arg3 & 0xffff0000u) | (arg3 == 0 ? 1u : 0u)) << 7;
    p3 = ((t | base) << 1) | (arg1 & 1u);
    p2 = (uint32_t)(uint8_t)((arg1 & 1u) | 0x1cu) | ((arg2 & 0xffu) << 8);
    CALL(Event_Post_5b9170, 0x8eu, p2, p3, 0u);
}
