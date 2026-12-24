#include "../decomp.h"

/* checks a per-side global flag and, if set, triggers an effect for this card */
typedef struct CardEffectState CardEffectState;
struct CardEffectState {
    uint16_t id;       /* 0x00 */
    uint8_t  side;     /* 0x02 */
    uint8_t  pad_03;   /* 0x03 */
    uint8_t  flags;    /* 0x04 */
};
_Static_assert(offsetof(CardEffectState, side) == 2 && offsetof(CardEffectState, flags) == 4, "CardEffectState");

GAME_FN(0x588d30, CDECLCALL, uint32_t, Card_TriggerEffect_588d30, (CardEffectState *state)) {
    if ((state->flags & 4) != 0) {
        return 0;
    }
    uint32_t bit = state->side & 1;
    uint32_t idx = (0xffffffffu - bit) & 1;
    if (*(uint8_t *)(0xa55d69 + idx * 0xd44) == 0) {
        return 0;
    }
    uint32_t id = state->id;
    uint32_t cardId = CALL_CDECL(0x4022e0, id, 0);
    uint32_t bit2 = state->side & 1;
    uint32_t r = CALL_CDECL(0x40c940, bit2, 5, cardId & 0xffff);
    return r & 0xffff0000;
}
