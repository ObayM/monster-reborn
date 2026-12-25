#include "../decomp.h"

/* handles a card event: looks up a card id, optionally posts status events, then posts a final event and notifies the board */
GAME_FN(0x5749b0, CDECLCALL, uint32_t, sub_5749b0, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t low = param_2 & 0xffu;
    uint32_t hi = (param_2 >> 8) & 0xffu;
    uint32_t idx = hi * 0x90u + (param_2 & 1u) * 0xd44u;

    if (param_4 == 1u) {
        uint32_t id = FIELD(uint16_t, (void *)Place_Card, idx) & 0xfffu;
        uint32_t card = CALL(Card_Kind, id);
        if ((card & 0xffffu) == 0x4eau) {
            uint32_t code = ((low != 0u) ? 0x8000u : 0u) | 0x88u;
            CALL(Event_Post, code, hi, 1u - (param_3 & 0xffu), 0u);
        }
        if ((FIELD(uint8_t, (void *)Place_Flags, idx) & 0x3cu) != 0u) {
            uint32_t code = ((low != 0u) ? 0x8000u : 0u) | 0x8au;
            CALL(Event_Post, code, hi, 0u, 0u);
        }
    }

    uint32_t code = ((param_1 != 0u) ? 0x8000u : 0u) | 0xb2u;
    CALL(Event_Post, code, param_2, param_3, param_4);

    uint32_t flag = GAME_VAR(uint8_t, Duel_Phase) & 1u;
    uint32_t packed = ((param_3 & 0xffffu) << 16) | (param_2 & 0xffffu);
    return CALL(Trigger_Post, flag, 0x1au, packed);
}
