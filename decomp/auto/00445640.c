#include "../decomp.h"

/* Refreshes up to three AI card picks (with uniqueness and skip-count logic) and updates the pick timer. */
typedef struct {
    uint8_t  pad00[0x1c];   /* 0x00 */
    int32_t  count;         /* 0x1c */
    uint32_t picks[3];      /* 0x20 */
    uint32_t flags[3];      /* 0x2c */
    uint32_t timer;         /* 0x38 */
    uint8_t  flag3c;        /* 0x3c */
} PickState;
_Static_assert(offsetof(PickState, count) == 0x1c &&
               offsetof(PickState, picks) == 0x20 &&
               offsetof(PickState, flags) == 0x2c &&
               offsetof(PickState, timer) == 0x38 &&
               offsetof(PickState, flag3c) == 0x3c, "PickState");

GAME_FN(0x445640, THISCALL, void, PickState_Update_445640, (PickState *self)) {
    uint32_t num, den;
    uint32_t pick[3];
    uint32_t flagv[3];
    uint32_t anyflag;
    uint32_t ways;
    int32_t attempt;
    int32_t pct;
    int32_t i;
    uint32_t r;
    uint32_t esi;

    pick[0] = ORIG_STACK(uint32_t, 0x28);
    pick[1] = ORIG_STACK(uint32_t, 0x2c);
    pick[2] = ORIG_STACK(uint32_t, 0x30);

    self->count = (CALL_CDECL(0x44b970) != 0) ? 3 : 1;

    CALL_CDECL(0x47da30, &num, &den);

    pct = (int32_t)(((uint32_t)num) * 100u) / (int32_t)den;
    ways = 1u + (uint32_t)(pct >= 80) + (uint32_t)(pct >= 90);

    anyflag = 0;
    attempt = 0;

    if ((int32_t)ways > 0) {
        do {
            i = 0;
            anyflag = 0;
            if (self->count > 0) {
                while (i < self->count) {
                    if (den == 0) {
                        r = 0;
                    } else {
                        r = CALL_THIS(0x55c140, (void *)0x5f25e8) % den;
                    }
                    esi = 1;
                    for (;;) {
                        uint16_t a = (uint16_t)CALL_CDECL(0x4024e0, esi);
                        uint16_t b = (uint16_t)CALL_CDECL(0x5bea40);
                        if ((uint16_t)(a & b) != 0) {
                            uint32_t oldr = r;
                            r = r - 1;
                            if (oldr == 0) {
                                pick[i] = esi;
                                break;
                            }
                        }
                        esi = esi + 1;
                        if ((int32_t)esi >= 0x45b)
                            break;
                    }
                    {
                        int32_t j = i - 1;
                        int32_t dup = 0;
                        while (j >= 0) {
                            if (pick[i] == pick[j]) { dup = 1; break; }
                            j--;
                        }
                        if (dup)
                            continue;
                    }
                    {
                        uint8_t bl = *(uint8_t *)(0xa53cccu + pick[i] * 2u);
                        uint32_t f = (bl == 0) ? 1u : 0u;
                        flagv[i] = f;
                        anyflag |= f;
                    }
                    i = i + 1;
                }
                if (anyflag != 0)
                    break;
            }
            attempt = attempt + 1;
        } while (attempt < (int32_t)ways);
    }

    for (i = 0; i < self->count; i = i + 1) {
        self->picks[i] = pick[i];
        self->flags[i] = flagv[i];
    }

    self->timer = (uint32_t)GAME_VAR(uint8_t, 0xa54dad);

    if (self->flag3c != 0) {
        self->timer = 0u;
        self->flag3c = 0u;
        return;
    }

    if (CALL_CDECL(0x44b970) != 0) {
        uint32_t rnd = CALL_THIS(0x55c140, (void *)0x5f25e8);
        self->timer = self->timer + (rnd & 7u) + 3u;
    } else {
        uint32_t rnd = CALL_THIS(0x55c140, (void *)0x5f25e8);
        self->timer = self->timer + (rnd % 10u) + 1u;
    }

    if ((int32_t)self->timer >= 0x14) {
        if (anyflag != 0) {
            self->timer = 0x11u;
            self->flag3c = 0u;
        } else {
            self->timer = 0u;
            self->flag3c = 1u;
        }
    } else {
        self->flag3c = 0u;
    }
}
