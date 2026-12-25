#include "../decomp.h"

typedef struct State_5886c0 {
    uint16_t w0;        /* 0x00 */
    uint8_t  b2;        /* 0x02 */
    uint8_t  pad3;      /* 0x03 */
    uint16_t flags;     /* 0x04 */
    uint16_t w6;        /* 0x06 */
    uint16_t w8;        /* 0x08 */
} State_5886c0;
_Static_assert(offsetof(State_5886c0, w0) == 0 && offsetof(State_5886c0, b2) == 2 &&
               offsetof(State_5886c0, flags) == 4 && offsetof(State_5886c0, w6) == 6 &&
               offsetof(State_5886c0, w8) == 8, "State_5886c0");

/* Dispatches the current input/state mode and updates the shared mode word. */
GAME_FN(0x5886c0, CDECLCALL, uint16_t, sub_5886c0, (State_5886c0 *p, uint32_t arg2)) {
    State_5886c0 *self = p;
    uint32_t v;

    if ((((uint8_t *)self)[4] & 0x04u) != 0) {
        return 0;
    }

    v = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);
    v -= 0x7fu;
    if (v == 0) {
        uint32_t side = (uint32_t)(self->b2 & 1u);
        uint32_t p3 = ((uint32_t)GAME_VAR(uint8_t, 0xa55c8b) << 8) | side;
        uint32_t r = CALL(Event_AddLink,
                                (uint32_t)(self->b2 & 1u),
                                (uint32_t)self->w0,
                                p3,
                                0xdu);
        return r & 0xffff0000u;
    }

    v -= 1u;
    if (v != 0) {
        return v & 0xffff0000u;
    }

    v = CALL(Effect_CanActivate, (uint16_t *)self, arg2, 0u);
    if (v == 0) {
        return 0;
    }
    if ((self->flags & 0xe000u) != 0x4000u) {
        return v & 0xffff0000u;
    }

    {
        uint32_t dword = ((uint32_t)self->w8 << 16) | (uint32_t)self->w6;
        uint32_t bit12_saved = (dword >> 12) & 1u;
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x08u);
        uint32_t r56a;
        uint32_t cur;
        uint32_t combo;
        uint32_t bit12;
        uint32_t r56cb;

        *slot = dword;

        r56a = CALL(Field_FindFreeZone, (uint32_t)(self->b2 & 1u));

        cur = *slot;
        combo = ((r56a & 0xffu) << 8) |
                (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);
        bit12 = (cur >> 12) & 1u;
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)combo;

        r56cb = CALL(Grave_FindCard, bit12, slot);
        if (r56cb != 0) {
            uint32_t r5 = CALL(Summon_SpecialAsk,
                                     (uint32_t)(self->b2 & 1u),
                                     slot,
                                     1u,
                                     0x20u,
                                     0x0eu,
                                     bit12_saved);
            return (r5 & 0xffff0000u) | 0x7fu;
        }
        return 0x7fu;
    }
}
