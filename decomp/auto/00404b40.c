#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;       /* 0x00 */
    void **obj;        /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 &&
               offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x404b40, CDECLCALL, void, sub_404b40, (void)) {
    uint8_t *f = (uint8_t *)guest_frame();
    uint32_t v0 = GAME_VAR(uint32_t, Event_Current);
    uint32_t p = (v0 & 0xffffu) >> 15;
    uint32_t b = (v0 >> 16) & 0xffu;
    uint32_t a = (v0 >> 24) & 0xffu;
    uint32_t bVar15 = (GAME_VAR(uint16_t, Event_Arg2) == 0x10u) ? 1u : 0u;
    uint32_t w6 = (uint32_t)GAME_VAR(uint16_t, Event_Arg3);
    uint32_t c8 = w6 & 8u;
    uint32_t esi_bit = w6 & 1u;
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t op = state & 0x7fu;

    *(uint32_t *)(f + 0x1c) = a;
    *(uint32_t *)(f + 0x18) = b;
    *(uint32_t *)(f + 0x14) = c8;

    switch (op) {
    case 0: {
        uint32_t s = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = s ^ (((s + 1u) ^ s) & 0x7fu);
        return;
    }

    case 1: {
        uint32_t s16 = CALL(Card_IdAt, p, a, b) & 0xffffu;
        if (s16 == 0u) {
            GAME_VAR(uint32_t, Command_State) &= 0xffffbfffu;
        } else {
            uint32_t r420 = CALL(Card_IsFaceUp, p, a, b);
            uint32_t r3a0 = CALL(Card_IsInDefense, p, a, b);
            uint32_t dval;

            if (a == 0xdu) {
                dval = 0u;
            } else if ((int32_t)a >= 0xc) {
                dval = 1u;
            } else {
                dval = b;
            }

            uint32_t high2 = ((r3a0 & 1u) |
                              (((uint32_t)(uint8_t)r420 << 1) & 0xffu)) & 0xffu;
            uint32_t word = (high2 << 8) | (dval & 0xffu);
            word = (((word << 5) | (a & 0x1fu)) << 1) | (p & 1u);
            *(uint16_t *)(f + 0x10) = (uint16_t)word;

            uint32_t alloc = CALL(new_54a1d0, 0x104u);
            uint32_t objptr = 0u;
            if (alloc != 0u) {
                objptr = CALL(DuelEffect_Init, alloc, s16, (uint32_t *)(f + 0x10));
            }

            uint32_t mgr = GAME_VAR(uint32_t, 0x5f3280);
            SharedRef *sh = (SharedRef *)(f + 0x20);

            sh->obj = NULL;
            sh->vtbl = (void **)0x5da438;
            sh->prev = NULL;
            sh->next = NULL;

            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), sh);

            if (objptr != 0u) {
                sh->obj = (void **)objptr;
                sh->prev = sh;
                sh->next = sh;
            }

            CALL(Vector_InsertN_40c570, mgr + 0x1328u,
                      *(uint32_t *)(mgr + 0x1330u), 1u, sh);

            sh->vtbl = (void **)0x5da438;

            {
                SharedRef *next = *(SharedRef * volatile *)&sh->next;
                if (next != NULL) {
                    if (next == sh) {
                        void **obj = *(void ** volatile *)&sh->obj;
                        if (obj != NULL) {
                            uint32_t vtbl = *(uint32_t *)obj;
                            uint32_t fn = *(uint32_t *)vtbl;
                            CALL_THIS(fn, obj, 1u);
                        }
                    } else {
                        SharedRef *prev = *(SharedRef * volatile *)&sh->prev;
                        next->prev = prev;
                        prev = *(SharedRef * volatile *)&sh->prev;
                        next = *(SharedRef * volatile *)&sh->next;
                        prev->next = next;
                    }
                }
            }
        }

        {
            uint32_t s = GAME_VAR(uint32_t, Command_State);
            GAME_VAR(uint32_t, Command_State) = s ^ (((s + 1u) ^ s) & 0x7fu);
        }
        return;
    }

    case 2: {
        uint32_t *card = (uint32_t *)CALL(Card_At, p, a, b);
        uint32_t shifted = (((esi_bit & 1u) | 2u) << 22);
        uint32_t old = *card;
        uint32_t val = (old & 0xff9fffffu) | shifted;

        *card = val;
        if (c8 != 0u) {
            val &= 0xffffbfffu;
            *card = val;
        }

        uint32_t cur = *card;
        if ((((cur >> 12) & 1u) == p) &&
            ((int32_t)a < 5) &&
            (bVar15 == 0u) &&
            (c8 == 0u)) {
            uint32_t do_or = 0u;
            uint32_t id1 = CALL(Card_Kind, (*card) & 0xfffu);
            if ((uint16_t)id1 < 0x780u) {
                do_or = 1u;
            } else {
                uint32_t id2 = CALL(Card_Kind, (*card) & 0xfffu);
                if ((uint16_t)id2 > 0x783u) {
                    do_or = 1u;
                }
            }

            if (do_or != 0u) {
                uint32_t idx = p & 1u;
                uint32_t *slot = (uint32_t *)(Player_State + idx * 0xd44u);
                *slot = *slot | 0x1000000u;
            }
        }

        CALL(Card_Copy, 0xa558b0u, card);

        {
            uint32_t edx_part = ((b & 0xffu) << 5) | (a & 0x1fu);
            uint32_t ec = (((p & 0xffu) ^ (c8 & 0xffu)) & 0xffu) & 1u;
            ec ^= c8;
            ec &= 0xc001u;

            uint16_t w14 = (uint16_t)(((edx_part << 1) | ec) & 0xffffu);
            *(uint16_t *)(f + 0x14) = w14;
        }

        {
            uint32_t r3 = CALL(Card_IsInDefense, p, a, b);
            uint32_t old14 = *(volatile uint32_t *)(f + 0x14);
            *(uint16_t *)(f + 0x14) =
                (uint16_t)((old14 & 0xbfffu) | ((r3 & 1u) << 14));
        }

        {
            uint32_t r4 = CALL(Card_IsFaceUp, p, a, b);
            uint32_t old14 = *(volatile uint32_t *)(f + 0x14);
            uint32_t comb14 = ((r4 << 15) | (old14 & 0x7fffu)) & 0xffffu;
            uint32_t rec = GAME_VAR(uint32_t, Moving_Card);
            uint32_t old10 = *(volatile uint32_t *)(f + 0x10);

            *(uint16_t *)(f + 0x14) = (uint16_t)comb14;

            uint32_t t = (((rec >> 12) & 1u) ^ (old10 & 1u));
            t ^= old10;
            t &= 0xc041u;
            t |= (((bVar15 != 0u ? 15u : 14u) | 0x20u) << 1);
            *(uint16_t *)(f + 0x10) = (uint16_t)t;
        }

        {
            uint32_t l1 = *(volatile uint32_t *)(f + 0x14) & 0xffffu;
            CALL(Card_TakeAway, l1 & 1u, (l1 >> 1) & 0x1fu, b);
        }

        {
            uint32_t s10d = *(volatile uint32_t *)(f + 0x10);
            uint32_t cfield = (bVar15 == 0u) ? ((s10d >> 6) & 0xffu) : 0u;
            uint32_t low = s10d & 0xffffu;
            CALL(Card_PutAt, low & 1u, (low >> 1) & 0x1fu, cfield, 0xa558b0u);
        }

        {
            uint32_t s10b = *(volatile uint32_t *)(f + 0x10) & 0xffffu;
            uint32_t rr3 = CALL(Card_IsInDefense,
                                      s10b & 1u,
                                      (s10b >> 1) & 0x1fu,
                                      (s10b >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)(f + 0x10);
            *(uint16_t *)(f + 0x10) =
                (uint16_t)((full & 0xbfffu) | ((rr3 & 1u) << 14));
        }

        {
            uint32_t s10c = *(volatile uint32_t *)(f + 0x10) & 0xffffu;
            uint32_t rr4 = CALL(Card_IsFaceUp,
                                      s10c & 1u,
                                      (s10c >> 1) & 0x1fu,
                                      (s10c >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)(f + 0x10);
            uint32_t cardid = GAME_VAR(uint32_t, Moving_Card) & 0xfffu;
            uint16_t new10 = (uint16_t)(((rr4 << 15) | (full & 0x7fffu)) & 0xffffu);

            *(uint16_t *)(f + 0x10) = new10;
            CALL(sub_40ce10, cardid,
                       (uint32_t *)(f + 0x14),
                       (uint32_t *)(f + 0x10));
        }

        {
            uint32_t s = GAME_VAR(uint32_t, Command_State);
            GAME_VAR(uint32_t, Command_State) = s ^ (((s + 1u) ^ s) & 0x7fu);
        }
        return;
    }

    case 3: {
        if ((esi_bit != 0u) && ((int32_t)(a + b) <= 10)) {
            uint32_t id = CALL(Card_Kind,
                                     GAME_VAR(uint32_t, Moving_Card) & 0xfffu);
            id &= 0xffffu;
            CALL(sub_403cb0, p, id);
        }

        {
            uint32_t s = GAME_VAR(uint32_t, Command_State);
            GAME_VAR(uint32_t, Command_State) = s ^ (((s + 1u) ^ s) & 0x7fu);
        }
        return;
    }

    case 4: {
        uint32_t mgr = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t cur = *(uint32_t *)(mgr + 0x132cu);

        if (cur != *(uint32_t *)(mgr + 0x1330u)) {
            do {
                uint32_t obj = *(uint32_t *)(cur + 4u);
                uint32_t vtbl = *(uint32_t *)obj;
                uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4u), obj);
                if ((r & 0xffu) != 0u) {
                    return;
                }
                cur += 0x10u;
            } while (cur != *(uint32_t *)(mgr + 0x1330u));

            state = GAME_VAR(uint32_t, Command_State);
        }

        state &= 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = state;
        return;
    }

    default:
        return;
    }
}
