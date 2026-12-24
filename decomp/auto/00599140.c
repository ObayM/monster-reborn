#include "../decomp.h"

typedef struct CardRef {
    uint16_t value; /* 0x00 */
    uint8_t side;   /* 0x02 */
} CardRef;
_Static_assert(offsetof(CardRef, value) == 0 && offsetof(CardRef, side) == 2, "CardRef");

GAME_FN(0x599140, CDECLCALL, uint32_t, sub_599140, (CardRef *p, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t local_b0 = GAME_VAR(uint32_t, 0xa55c8c) & 0xff;
    uint32_t uVar10 = (uint32_t)GAME_VAR(uint16_t, 0xa55c8a) >> 8;
    uint32_t card = 0;
    uint32_t idx;

    idx = CALL_CDECL(0x598ed0, (uint32_t)p->value);
    uint32_t named = FIELD(uint32_t, &GAME_VAR(uint32_t, 0x5ed060), idx * 4) & 0x1fff;

    if (b == 0) {
        uint32_t off = ((a & 1) * 0xd44) + c * 0x90;

        card = FIELD(uint16_t, &GAME_VAR(uint16_t, 0xa55d74), off) & 0xfff;

        if (CALL_CDECL(0x56a140, (uint32_t)(p->side & 1), a, c) == 0) {
            return 0;
        }
        if (a != (uint32_t)(p->side & 1)) {
            if ((FIELD(uint8_t, &GAME_VAR(uint8_t, 0xa55d7a), off) & 2) == 0) {
                return 0;
            }
        }
        if ((int32_t)CALL_CDECL(0x56a030, (uint32_t)(p->side & 1)) < 0) {
            if (a != (uint32_t)(p->side & 1)) {
                return 0;
            }
            if (CALL_CDECL(0x569e10, a, c) == 0) {
                return 0;
            }
        }
    } else if (b == 0xb) {
        uint32_t index = ((a & 1) * 0x351) + c;

        card = FIELD(uint16_t, &GAME_VAR(uint16_t, 0xa56434), index * 4) & 0xfff;

        if (a != (uint32_t)(p->side & 1)) {
            return 0;
        }
        if ((int32_t)CALL_CDECL(0x56a030, (uint32_t)(p->side & 1)) < 0) {
            return 0;
        }

        uint32_t id = CALL_CDECL(0x4022e0, card);
        if ((id & 0xffff) == named) {
            uint32_t id2 = CALL_CDECL(0x4022e0, card);
            if ((int32_t)CALL_CDECL(0x56d2c0, a, id2) < 2) {
                return 0;
            }
        }
    }

    if ((uint16_t)CALL_CDECL(0x4025d0, card) >= 0x15) {
        return 0;
    }

    uint32_t v = CALL_CDECL(0x4026c0, card) & 0xffff;
    if ((int32_t)v >= (int32_t)uVar10) {
        uint32_t v2 = CALL_CDECL(0x4026c0, card) & 0xffff;
        if ((int32_t)v2 < (int32_t)(uVar10 + local_b0)) {
            return 1;
        }
    }

    v = CALL_CDECL(0x4026c0, card) & 0xffff;
    if ((int32_t)local_b0 >= (int32_t)v) {
        local_b0 = CALL_CDECL(0x4026c0, card) & 0xffff;
    }

    uint32_t current = CALL_CDECL(0x4026c0, card) & 0xffff;
    uint32_t delta = uVar10 - current;

    uint32_t local_a8[42];
    uint32_t outCount = 0;

    uint32_t side = (uint32_t)(p->side & 1);
    uint32_t count = FIELD(uint8_t, &GAME_VAR(uint8_t, 0xa55d68), side * 0xd44);
    if (count != 0) {
        uint32_t i = 0;
        do {
            if (!(b == 0xb && c == i)) {
                card = FIELD(uint16_t, &GAME_VAR(uint16_t, 0xa56434),
                             side * 0xd44 + i * 4) & 0xfff;

                uint32_t id = CALL_CDECL(0x4022e0, card);
                if ((id & 0xffff) == named) {
                    named = 0xffffffff;
                } else if (outCount < 0x2a) {
                    local_a8[outCount] = CALL_CDECL(0x4026c0, card) & 0xffff;
                    outCount++;
                }
            }

            i++;
            side = (uint32_t)(p->side & 1);
            count = FIELD(uint8_t, &GAME_VAR(uint8_t, 0xa55d68), side * 0xd44);
        } while (i < count);
    }

    for (uint32_t outer = 0; outer < 2; outer++) {
        uint32_t rowOff = 0;
        uint32_t inner = 0;

        do {
            if (CALL_CDECL(0x56a140, (uint32_t)(p->side & 1), outer, inner) != 0) {
                uint32_t include = 0;

                if (a == outer) {
                    if (b != 0 || c != inner) {
                        include = 1;
                    }
                } else {
                    uint32_t os = outer & 1;
                    if ((FIELD(uint8_t, &GAME_VAR(uint8_t, 0xa55d7a),
                               rowOff + os * 0xd44) & 2) != 0) {
                        include = 1;
                    }
                }

                if (include && outCount < 0x2a) {
                    uint32_t os = outer & 1;
                    uint16_t raw = FIELD(uint16_t, &GAME_VAR(uint16_t, 0xa55d74),
                                         rowOff + os * 0xd44);
                    local_a8[outCount] = CALL_CDECL(0x4026c0, (uint32_t)(raw & 0xfff)) & 0xffff;
                    outCount++;
                }
            }

            inner++;
            rowOff += 0x90;
        } while (rowOff < 0x2d0);
    }

    return CALL_CDECL(0x599570, (uint32_t)(uintptr_t)local_a8,
                      outCount - 1, delta, local_b0);
}
