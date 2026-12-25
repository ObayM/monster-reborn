#include "../decomp.h"

typedef struct CardRef {
    uint16_t value; /* 0x00 */
    uint8_t side;   /* 0x02 */
} CardRef;
_Static_assert(offsetof(CardRef, value) == 0 && offsetof(CardRef, side) == 2, "CardRef");

/* can this card be given up, with the rest still able to make up the levels? */
GAME_FN(0x599140, CDECLCALL, uint32_t, Ritual_CanPay, (CardRef *p, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t local_b0 = GAME_VAR(uint32_t, Ask_CostStep) & 0xff;
    uint32_t uVar10 = (uint32_t)GAME_VAR(uint16_t, Ask_RunStep) >> 8;
    uint32_t card = 0;
    uint32_t idx;

    idx = CALL(Ritual_Find, (uint32_t)p->value);
    uint32_t named = FIELD(uint32_t, &GAME_VAR(uint32_t, Ritual_List), idx * 4) & 0x1fff;

    if (b == 0) {
        uint32_t off = ((a & 1) * 0xd44) + c * 0x90;

        card = FIELD(uint16_t, &GAME_VAR(uint16_t, Place_Card), off) & 0xfff;

        if (CALL(Place_CanTribute, (uint32_t)(p->side & 1), a, c) == 0) {
            return 0;
        }
        if (a != (uint32_t)(p->side & 1)) {
            if ((FIELD(uint8_t, &GAME_VAR(uint8_t, Place_Flags), off) & 2) == 0) {
                return 0;
            }
        }
        if ((int32_t)CALL(Field_FindFreeZone, (uint32_t)(p->side & 1)) < 0) {
            if (a != (uint32_t)(p->side & 1)) {
                return 0;
            }
            if (CALL(Zone_IsUsable, a, c) == 0) {
                return 0;
            }
        }
    } else if (b == 0xb) {
        uint32_t index = ((a & 1) * 0x351) + c;

        card = FIELD(uint16_t, &GAME_VAR(uint16_t, Player_Hand), index * 4) & 0xfff;

        if (a != (uint32_t)(p->side & 1)) {
            return 0;
        }
        if ((int32_t)CALL(Field_FindFreeZone, (uint32_t)(p->side & 1)) < 0) {
            return 0;
        }

        uint32_t id = CALL(Card_Kind, card);
        if ((id & 0xffff) == named) {
            uint32_t id2 = CALL(Card_Kind, card);
            if ((int32_t)CALL(Hand_CountKind, a, id2) < 2) {
                return 0;
            }
        }
    }

    if ((uint16_t)CALL(Card_Type, card) >= 0x15) {
        return 0;
    }

    uint32_t v = CALL(Card_Level, card) & 0xffff;
    if ((int32_t)v >= (int32_t)uVar10) {
        uint32_t v2 = CALL(Card_Level, card) & 0xffff;
        if ((int32_t)v2 < (int32_t)(uVar10 + local_b0)) {
            return 1;
        }
    }

    v = CALL(Card_Level, card) & 0xffff;
    if ((int32_t)local_b0 >= (int32_t)v) {
        local_b0 = CALL(Card_Level, card) & 0xffff;
    }

    uint32_t current = CALL(Card_Level, card) & 0xffff;
    uint32_t delta = uVar10 - current;

    uint32_t local_a8[42];
    uint32_t outCount = 0;

    uint32_t side = (uint32_t)(p->side & 1);
    uint32_t count = FIELD(uint8_t, &GAME_VAR(uint8_t, Player_HandCount), side * 0xd44);
    if (count != 0) {
        uint32_t i = 0;
        do {
            if (!(b == 0xb && c == i)) {
                card = FIELD(uint16_t, &GAME_VAR(uint16_t, Player_Hand),
                             side * 0xd44 + i * 4) & 0xfff;

                uint32_t id = CALL(Card_Kind, card);
                if ((id & 0xffff) == named) {
                    named = 0xffffffff;
                } else if (outCount < 0x2a) {
                    local_a8[outCount] = CALL(Card_Level, card) & 0xffff;
                    outCount++;
                }
            }

            i++;
            side = (uint32_t)(p->side & 1);
            count = FIELD(uint8_t, &GAME_VAR(uint8_t, Player_HandCount), side * 0xd44);
        } while (i < count);
    }

    for (uint32_t outer = 0; outer < 2; outer++) {
        uint32_t rowOff = 0;
        uint32_t inner = 0;

        do {
            if (CALL(Place_CanTribute, (uint32_t)(p->side & 1), outer, inner) != 0) {
                uint32_t include = 0;

                if (a == outer) {
                    if (b != 0 || c != inner) {
                        include = 1;
                    }
                } else {
                    uint32_t os = outer & 1;
                    if ((FIELD(uint8_t, &GAME_VAR(uint8_t, Place_Flags),
                               rowOff + os * 0xd44) & 2) != 0) {
                        include = 1;
                    }
                }

                if (include && outCount < 0x2a) {
                    uint32_t os = outer & 1;
                    uint16_t raw = FIELD(uint16_t, &GAME_VAR(uint16_t, Place_Card),
                                         rowOff + os * 0xd44);
                    local_a8[outCount] = CALL(Card_Level, (uint32_t)(raw & 0xfff)) & 0xffff;
                    outCount++;
                }
            }

            inner++;
            rowOff += 0x90;
        } while (rowOff < 0x2d0);
    }

    return CALL(Ritual_LevelsAddUp, (uint32_t)(uintptr_t)local_a8,
                      outCount - 1, delta, local_b0);
}
