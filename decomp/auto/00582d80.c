#include "../decomp.h"

/* apparently validates a card/selection descriptor against current game state */
typedef struct Pair16 Pair16;
struct Pair16 {
    uint16_t w0; /* 0x00 */
    uint16_t w1; /* 0x02 */
};
_Static_assert(offsetof(Pair16, w0) == 0 && offsetof(Pair16, w1) == 2, "Pair16");

GAME_FN(0x582d80, CDECLCALL, uint32_t, CanUse_LadyPanther, (const Pair16 *param_1, int32_t param_2)) {
    uint16_t w1 = param_1->w1;

    if ((w1 & 0x3000u) == 0x2000u) {
        if (param_2 != 0) {
            return 0;
        }
        if ((((uint8_t)w1 ^ GAME_VAR(uint8_t, Duel_Phase)) & 1u) != 0) {
            return 0;
        }
        if ((GAME_VAR(uint8_t, Duel_Flags) & 1u) != 0) {
            return 0;
        }

        uint32_t id1 = CALL(Card_Kind, (uint32_t)param_1->w0);
        uint32_t bit1 = (uint32_t)(param_1->w1 & 1u);
        uint32_t r1 = CALL(Player_HasMark, bit1, id1);
        if (r1 == 0) {
            return 0;
        }

        uint32_t id2 = CALL(Card_Kind, (uint32_t)param_1->w0);
        uint32_t bit2 = (uint32_t)(param_1->w1 & 1u);
        uint32_t r2 = CALL(Selection_Build, bit2, id2, 0u);
        if (r2 == 0) {
            return 0;
        }
    } else {
        uint32_t v = (uint32_t)w1;
        uint32_t a = ((v >> 14) & 1u) ^ (v & 1u);
        uint32_t b = v & 1u;
        uint32_t c = (v >> 1) & 0x1fu;
        uint32_t r = CALL(Place_CanTribute, a, b, c);
        if (r == 0) {
            return 0;
        }
    }
    return 1;
}
