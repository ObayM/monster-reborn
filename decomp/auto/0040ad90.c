#include "../decomp.h"

/* advances a 2-state global state machine; state 0 configures an entry, state 1 polls and clears a flag */
GAME_FN(0x40ad90, CDECLCALL, void, Slot_StateStep, (void)) {
    uint32_t id = GAME_VAR(uint32_t, Event_Current);
    uint32_t bit = (id & 0xffff) >> 15;
    uint32_t hi = (id >> 16) & 0xffff;
    CALL(Card_FromKind, hi);
    uint32_t idx = GAME_VAR(uint32_t, Event_Arg2) & 0xffff;
    uint32_t entry = CALL(Slot_GetEntry, bit, 0xb, idx);
    uint32_t st = GAME_VAR(uint32_t, Command_State);
    uint32_t kind = st & 0x7f;
    if (kind == 0) {
        if (entry != 0) {
            uint16_t buf[2] = {0, 0};
            CALL(GetField24_418b50, entry, &buf[1]);
            buf[0] = (uint16_t)(buf[1] | 0x8000);
            CALL(sub_4189d0, entry, &buf[0]);
            bit &= 1;
            *(uint32_t *)(entry + 0x18) = 1;
            *(uint32_t *)(entry + 0x1c) = 0x200;
            uint32_t *slot = (uint32_t *)Player_State + bit * 849;
            *slot |= 0x10;
            st = GAME_VAR(uint32_t, Command_State);
        }
        st ^= ((st + 1) ^ st) & 0x7f;
        GAME_VAR(uint32_t, Command_State) = st;
        return;
    }
    if (kind == 1) {
        if (entry != 0) {
            GAME_VAR(uint32_t, Cursor_CardObject) = entry;
        }
        uint32_t obj = GAME_VAR(uint32_t, 0x5f300c);
        uint32_t r = CALL(sub_41d050, obj);
        if ((uint8_t)r != 0) return;
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        v &= 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = v;
        return;
    }
}
