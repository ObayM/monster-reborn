#include "../decomp.h"

/* scans five card-table entries to build a bitmask, then invokes the two state helpers */
typedef struct State_585f50 {
    uint16_t v0; /* 0x00 */
    uint16_t v1; /* 0x02 */
} State_585f50;
_Static_assert(offsetof(State_585f50, v0) == 0 && offsetof(State_585f50, v1) == 2, "State_585f50");

GAME_FN(0x585f50, CDECLCALL, uint32_t, Run_WeatherReport, (State_585f50 *self)) {
    uint32_t mask = 0;
    int32_t off = 0x2d0;
    int32_t slot = 5;
    uint8_t *table = (uint8_t *)Place_Card;

    while (off < 0x5a0) {
        uint32_t side = (uint32_t)(((uint8_t *)self)[2] & 1u);
        uint32_t sel = (0xffffffffu - side) & 1u;
        uint32_t table_off = (uint32_t)off + 0xd44u * sel;
        uint32_t card = (uint32_t)(*(uint16_t *)(table + table_off)) & 0xfffu;
        uint8_t flags = table[6 + table_off];

        if ((flags & 2u) != 0u) {
            uint32_t id = CALL(Card_Kind, card);
            if ((id & 0xffffu) == 0x15bu) {
                uint32_t side2 = (uint32_t)(((uint8_t *)self)[2] & 1u);
                uint32_t shift = (uint32_t)slot + 0x10u - (side2 << 4);
                mask |= 1u << (shift & 31u);
            }
        }

        off += 0x90;
        slot += 1;
    }

    uint32_t result = CALL(Field_DestroyBy, self, mask);

    if (mask != 0u) {
        uint16_t w1 = self->v1;
        uint8_t g = GAME_VAR(uint8_t, Duel_Phase);
        uint32_t val = (uint32_t)(g & 1u) ^ (uint32_t)(w1 & 1u);

        if (((((uint8_t)w1) ^ g) & 1u) == 0u && (g & 0x0eu) == 0x08u) {
            val = 2;
        }
        val &= 0x0fu;

        uint32_t arg1 = (uint32_t)(w1 & 1u);
        uint32_t arg2 = (uint32_t)self->v0;
        uint32_t arg3 = (val << 4) | 3u;

        result = CALL(Player_AddMark, arg1, arg2, arg3);
    }

    return result & 0xffff0000u;
}
