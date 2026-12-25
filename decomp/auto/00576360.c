#include "../decomp.h"

typedef struct CardSlot {
    uint32_t data;           /* 0x00: low 12 bits = card id, bit 12, bits 24..30 */
    uint8_t  pad04[2];       /* 0x04 */
    uint8_t  flags;          /* 0x06: bit 1 */
    uint8_t  pad07[3];       /* 0x07 */
    uint16_t count;          /* 0x0a: number of entries */
    uint8_t  entries[0x80];  /* 0x0c: word entries at 0x0c, flag bytes at 0x4c, stride 2 */
    uint32_t extra;          /* 0x8c */
} CardSlot;

_Static_assert(offsetof(CardSlot, data) == 0x00, "data");
_Static_assert(offsetof(CardSlot, flags) == 0x06, "flags");
_Static_assert(offsetof(CardSlot, count) == 0x0a, "count");
_Static_assert(offsetof(CardSlot, entries) == 0x0c, "entries");
_Static_assert(offsetof(CardSlot, extra) == 0x8c, "extra");
_Static_assert(sizeof(CardSlot) == 0x90, "size");

static CardSlot *cslot_at(uint32_t side, uint32_t idx) {
    CardSlot *base = &GAME_VAR(CardSlot, Place_Card);
    return (CardSlot *)((uint8_t *)base + (side & 1u) * 0xd44u + idx * 0x90u);
}

static int cslot_bitcond(CardSlot *s) {
    uint32_t f = s->flags;
    uint32_t e = s->extra;
    return (int)(((f >> 1) & ~(e >> 5) & ~(e >> 1)) & 1u);
}

/* also marks what goes together with it, like the letters of Destiny Board */
GAME_FN(0x576360, CDECLCALL, void, Place_MarkLeaving,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    uint32_t uVar7 = CALL(Card_IdAt, param_1, param_2, 0);
    uint16_t sVar4 = (uint16_t)CALL(Card_Type, param_4);
    if (sVar4 == 0x16 && CALL(Monster_IgnoresSpells, param_1, param_2) != 0)
        return;
    if ((uint16_t)uVar7 == 0)
        return;

    uint32_t shifted = param_1 << 4;
    uint32_t bit = 1u << ((shifted + param_2) & 31u);
    uint32_t cur = GAME_VAR(uint32_t, Place_Leaving);
    if (cur & bit)
        return;
    GAME_VAR(uint32_t, Place_Leaving) = cur | bit;

    uint16_t uVar5 = (uint16_t)CALL(Card_Kind, uVar7);

    if (uVar5 > 0x488) {
        if (uVar5 == 0x5f8 || (uVar5 > 0x604 && uVar5 <= 0x608)) {
            if ((int32_t)param_2 >= 5) {
                CardSlot *own = cslot_at(param_1, param_2);
                if ((own->flags & 2) != 0 &&
                    CALL(Field_CountActive, param_1, 0x5f8) != 0) {
                    for (uint32_t j = 5; j < 10; j++) {
                        CardSlot *s;
                        uint16_t id;
                        if (j == param_2)
                            continue;
                        s = cslot_at(param_1, j);
                        if ((s->data & 0xfff) == 0)
                            continue;
                        if ((s->flags & 2) == 0)
                            continue;
                        id = (uint16_t)CALL(Card_Kind, s->data & 0xfff);
                        if (!(id == 0x5f8 || (id > 0x604 && id <= 0x608)))
                            continue;
                        {
                            uint32_t v = (uint16_t)CALL(Card_FromKind, 0x5f8);
                            CALL(Place_MarkLeaving, param_1, j, 1, v);
                        }
                    }
                }
            }
        }
    } else if (uVar5 == 0x488) {
        if (param_3 != 0) {
            CardSlot *own = cslot_at(param_1, param_2);
            if (cslot_bitcond(own)) {
                uint16_t r = (uint16_t)CALL(Place_FindEquipped, param_1, param_2);
                if (r != 0xffff) {
                    uint32_t lo = r & 0xff;
                    uint32_t hi = (r >> 8) & 0xff;
                    CardSlot *t = cslot_at(lo, hi);
                    if ((t->data & 0xfff) != 0 && (t->flags & 2) != 0)
                        CALL(Place_MarkLeaving, lo, hi, 1, uVar7 & 0xffff);
                }
            }
        }
    } else if (uVar5 == 0x3ba) {
        if (param_3 != 0) {
            for (uint32_t side = 0; side < 2; side++) {
                for (uint32_t j = 0; j < 5; j++) {
                    CardSlot *s = cslot_at(side, j);
                    if ((s->flags & 2) != 0 &&
                        CALL(Card_IsToon, s->data & 0xfff) != 0) {
                        uint32_t d = s->data;
                        uint32_t a2 = ((d >> 0xc) & 1) + ((d >> 0x18) & 0x7f) * 2;
                        if (CALL(Card_IsProhibited, d & 0xfff, a2) == 0)
                            CALL(Place_MarkLeaving, side, j, 1, uVar7 & 0xffff);
                    }
                }
            }
        }
    } else if (uVar5 == 0x447) {
        CardSlot *own = cslot_at(param_1, param_2);
        if (cslot_bitcond(own)) {
            uint16_t r = (uint16_t)CALL(Place_FindEquipped, param_1, param_2);
            if (r != 0xffff)
                CALL(Place_MarkLeaving, r & 0xff, (r >> 8) & 0xff, 1, uVar7 & 0xffff);
        }
    }

    if (param_2 == 10) {
        CardSlot *s10 = cslot_at(param_1, 10);
        if ((s10->flags & 2) != 0) {
            uint32_t side2 = (~param_1) & 1u;
            CardSlot *s10b = cslot_at(side2, 10);
            if ((s10b->data & 0xfff) == 0 ||
                (s10b->flags & 2) == 0 ||
                (GAME_VAR(uint32_t, Place_Leaving) &
                 (1u << ((0x1a - shifted) & 31u))) != 0) {
                if ((uint16_t)CALL(Card_Kind, uVar7) == 0x14d) {
                    for (uint32_t s = 0; s < 2; s++) {
                        for (uint32_t j = 5; j <= 10; j++) {
                            CardSlot *e = cslot_at(s, j);
                            if ((uint16_t)CALL(Card_Kind, e->data & 0xfff) == 0x58f &&
                                (e->flags & 2) != 0 &&
                                (((uint8_t *)e)[0x8c] & 0x20) == 0) {
                                CALL(Place_MarkLeaving, s, j, 1, uVar7 & 0xffff);
                            }
                        }
                    }
                }
            }
        }
    }

    {
        uint32_t side = param_1 & 1u;
        CardSlot *own = cslot_at(side, param_2);
        if (own->count != 0) {
            uint8_t *p = (uint8_t *)own;
            uint32_t i = 0;
            do {
                uint16_t w = *(uint16_t *)(p + 0x0c + 2 * i);
                uint8_t fl = p[0x4c + 2 * i];
                uint32_t lo = w & 0xff;
                uint32_t hi = (w >> 8) & 0xff;
                uint32_t kind = fl & 0xf;
                if (kind == 1 || kind == 4 || kind == 5) {
                    CardSlot *t = cslot_at(lo, hi);
                    if ((t->data & 0xfff) != 0)
                        CALL(Place_MarkLeaving, lo, hi, 1, 0);
                } else if (kind == 2 || kind == 6 || kind == 7) {
                    CardSlot *t = cslot_at(lo, hi);
                    uint16_t id = (uint16_t)CALL(Card_Kind, t->data & 0xfff);
                    if (id == 0x4dc || id == 0x589) {
                        if ((((uint8_t *)t)[0x8c] & 0x20) == 0)
                            CALL(Place_MarkLeaving, lo, hi, 1, 0);
                    } else if (id == 0x15c || id == 0x447) {
                        if ((((uint8_t *)t)[0x8c] & 0x20) == 0 && param_3 != 0)
                            CALL(Place_MarkLeaving, lo, hi, 1, 0);
                    }
                }
                i++;
            } while (i < (uint32_t)own->count);
        }
    }
}
