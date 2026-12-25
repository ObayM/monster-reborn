#include "../decomp.h"

/* Handles a state action based on byte Ask_RunStep, posting an event and updating a table entry. */
typedef struct StateParam StateParam;
struct StateParam {
    uint16_t w0; /* 0x00 */
    uint16_t w2; /* 0x02 */
    uint8_t b4;  /* 0x04 */
};
_Static_assert(offsetof(StateParam, w0) == 0 && offsetof(StateParam, w2) == 2 &&
               offsetof(StateParam, b4) == 4, "StateParam");

GAME_FN(0x58ed20, CDECLCALL, uint16_t, StateHandler_58ed20, (StateParam *p)) {
    if (p->b4 & 4) {
        return 0;
    }

    uint32_t state = GAME_VAR(uint8_t, Ask_RunStep);
    if (state == 0x7f) {
        uint32_t r = CALL(Rand_Range, 2);
        uint32_t raw = (r & 0xffff0000u) | (uint32_t)p->w2;
        uint32_t ev1 = (raw << 15) | 0xe0u;
        uint32_t ev2 = GAME_VAR(uint16_t, Dialog_Answer);
        uint32_t cnt = (((uint32_t)p->w2 & 0xffu) >> 1) & 0x1fu;

        CALL(Event_Post, ev1, ev2, r, cnt);

        uint32_t stored = GAME_VAR(uint16_t, Dialog_Answer);
        if (r == stored) {
            uint32_t b = (uint32_t)p->w2 & 1u;
            uint16_t val = *(uint16_t *)(uintptr_t)(Player_HandCount + b * 0xd44u);
            uint32_t v8 = (uint32_t)val & 0xffu;
            if (v8 < 5u) {
                CALL(sub_578b60, b, 5u - v8);
            }
            return 0xa;
        } else {
            uint32_t b = (uint32_t)p->w2 & 1u;
            uint32_t w0 = (uint32_t)p->w0;
            CALL(Dispatch_579790, b, w0, 0x23);
            return 0xa;
        }
    }

    if (state != 0x80) {
        return 0;
    }

    uint32_t v = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
    uint32_t sh = (uint32_t)p->w2 & 1u;
    if (((v >> (sh & 31u)) & 1u) != 0) {
        uint32_t r = CALL(Rand_Range, 2);
        GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)r;
        return 0x7f;
    }

    CALL(Dialog_SetText, 0x38);
    CALL(Dialog_SetKind, 7, 0);
    return 0x7f;
}
