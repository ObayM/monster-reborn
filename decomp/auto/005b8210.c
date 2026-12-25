#include "../decomp.h"

typedef struct PEnt PEnt;
struct PEnt {
    uint16_t flags; /* 0x00 */
    uint16_t card;  /* 0x02 */
    int32_t a;      /* 0x04 */
    int32_t b;      /* 0x08 */
    uint32_t c;     /* 0x0c */
};
_Static_assert(sizeof(PEnt) == 0x10 && offsetof(PEnt, card) == 2 && offsetof(PEnt, a) == 4 && offsetof(PEnt, b) == 8 && offsetof(PEnt, c) == 0xc, "PEnt");

GAME_FN(0x5b8210, CDECLCALL, void, Battle_CalcResult, (int32_t param_1)) {
    PEnt *E = (PEnt *)Battle_Fighters;
    uint32_t side = GAME_VAR(uint32_t, Battle_State) & 1;
    uint32_t other = (GAME_VAR(uint32_t, Battle_State) & 0xffff) >> 1 & 1;
    PEnt *me = &E[side];
    PEnt *op = &E[1 - side];
    uint32_t r5, local8, diff = 0, ebpv;
    int32_t ia, ib;
    uint32_t id;

    r5 = CALL(Card_IsProhibited, (uint32_t)me->card, (uint32_t)(me->flags >> 8));
    if ((GAME_VAR(uint32_t, Battle_State) & 4) == 0) {
        local8 = CALL(Card_IsProhibited, (uint32_t)op->card, (uint32_t)(op->flags >> 8));
    } else {
        local8 = 0;
    }
    if (GAME_VAR(uint32_t, Battle_State) & 0x20) me->a = 0;
    {
        uint32_t p;
        for (p = Battle_Fighters; (int32_t)p < Battle_AttackerCard; p += 0x10) {
            *(uint16_t *)p = *(uint16_t *)p & 0xff2f;
            *(uint32_t *)(p + 0xc) = 0;
        }
    }
    ia = me->a;
    if (GAME_VAR(uint32_t, Battle_State) & 4) {
        op->c = (uint32_t)ia;
    } else {
        uint16_t dx = op->flags & 0x20;
        ib = dx ? op->b : op->a;
        if (ia == ib) {
            if (dx == 0 && ia > 0) {
                me->flags |= 0x10;
                op->flags |= 0x10;
            }
        } else if (ia > ib) {
            diff = (uint32_t)(ia - ib);
            if (dx == 0) {
                op->flags |= 0x10;
                op->c = diff;
            } else {
                int set = 0;
                if (r5 == 0 && (uint16_t)CALL(Card_Kind, (uint32_t)me->card) == 0x53d) {
                    set = 1;
                } else if (CALL(Place_CountAttachedBy, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x521, side) != 0) {
                    set = 1;
                } else if (CALL(Place_CountAttachedBy, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x604, side) != 0) {
                    set = 1;
                }
                if (set) {
                    uint16_t f = op->flags;
                    op->c = diff;
                    op->flags = (uint16_t)(((side == other) << 6) | (f & 0xffbf));
                }
                if (CALL(Place_CountAttachedBy, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x521, 1 - side) != 0 ||
                    CALL(Place_CountAttachedBy, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x604, 1 - side) != 0) {
                    me->flags |= 0x80;
                    me->c = diff;
                }
                op->flags |= 0x10;
            }
        } else {
            me->c = (uint32_t)(ib - ia);
            if ((op->flags & 0x20) == 0) me->flags |= 0x10;
        }
    }
    if (me->c > 0xffff) me->c = 0xffff;
    if (op->c > 0xffff) op->c = 0xffff;
    ebpv = 0;
    if (side != other) {
        if (*(uint32_t *)(Player_State + other * 0xd44) & 0x400000) {
            op->flags &= 0xffef;
            op->c = 0;
        }
        if (*(uint32_t *)(Player_State + side * 0xd44) & 0x400000) {
            me->flags &= 0xffef;
            me->c = 0;
        }
    }
    if (CALL(Terrain_Is, 0x14d) != 0) {
        if (op->c != ebpv) {
            if ((int32_t)CALL(Field_CountActive, (((uint32_t)(op->flags & 0xff) >> 6) & 1) ^ other, 0x58f) > 0)
                op->c = 0;
        }
        if (me->c != ebpv) {
            if ((int32_t)CALL(Field_CountActive, (((uint32_t)(me->flags & 0xff) >> 6) & 1) ^ side, 0x58f) > 0)
                me->c = 0;
        }
    }
    if (GAME_VAR(uint32_t, Battle_State) & 4) return;

    if (r5 == 0) {
        id = CALL(Card_Kind, (uint32_t)me->card) & 0xffff;
        if (id > 0x4cf) {
            if (id == 0x4e3) {
                if ((uint32_t)op->a >= 0x76c) me->flags &= 0xffef;
                goto after1;
            } else if (id == 0x536) {
                goto l8652;
            }
            goto after1;
        }
        if (id == 0x4cf) {
            uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
            if ((uint32_t)(al & 1) == side && (al & 0xe) == 6) {
                me->flags &= 0xffef;
                if ((me->flags & 0xc0) == 0) me->c = 0;
                if (param_1 != 0) {
                    CALL(Event_ShowEffect, side, (uint32_t)me->card, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7);
                    CALL(Event_Post_Flag, side, (uint32_t)me->card,
                               (((GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7) << 8) | other, 0xc);
                }
            }
        } else if (id == 0x199) {
            uint16_t r = (uint16_t)CALL(Monster_Attribute, other, (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7);
            if (r == 2 && param_1 != 0) {
                CALL(Event_Post_Flag, other, (uint32_t)me->card,
                           (((GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7) << 8) | other, 3);
            }
        } else if (id == 0x2da) {
            goto l8652;
        }
        goto after1;
    l8652:
        if (me->flags & 0x10) {
            uint16_t r = (uint16_t)CALL(Place_FindAbsorbed, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7);
            if (r != 0xffff) {
                me->flags &= 0xffef;
                if (param_1 != 0) {
                    uint32_t v = (((GAME_VAR(uint32_t, Battle_State) >> 8) & 7) << 8) | (side & 0xff);
                    uint32_t g = CALL(Card_FromKind, 0x2da);
                    CALL(Event_Post_Flag, side, g, v, 3);
                }
            }
        }
    }
after1:
    if (local8 == 0) {
        id = CALL(Card_Kind, (uint32_t)op->card) & 0xffff;
        if (id > 0x4e3) {
            if (id != 0x536) goto l87b0;
        } else if (id == 0x4e3) {
            if ((uint32_t)me->a >= 0x76c) op->flags &= 0xffef;
            goto l87b0;
        } else if (id != 0x2da) {
            if (id == 0x4cf) {
                uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
                if ((uint32_t)(al & 1) == other && (al & 0xe) == 6) {
                    op->flags &= 0xffef;
                    if ((op->flags & 0xc0) == 0) op->c = 0;
                }
            }
            goto l87b0;
        }
        if (op->flags & 0x10) {
            uint16_t r = (uint16_t)CALL(Place_FindAbsorbed, other, (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7);
            if (r != 0xffff) {
                op->flags &= 0xffef;
                if (param_1 == 0) return;
                {
                    uint32_t v = (((GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7) << 8) | other;
                    uint32_t g = CALL(Card_FromKind, 0x2da);
                    CALL(Event_Post_Flag, other, g, v, 3);
                }
            }
        }
    }
l87b0:
    if (param_1 != 0) {
        if (CALL(Place_CountAttached, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7, 0x49e) != 0 &&
            (uint16_t)CALL(Monster_Race, other, (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7) == 1) {
            uint32_t v = (((GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7) << 8) | other;
            uint32_t g = CALL(Card_FromKind, 0x49e);
            CALL(Event_Post_Flag, other, g, v, 3);
        }
        if (CALL(Place_CountAttached, other, (GAME_VAR(uint32_t, Battle_State) >> 0xb) & 7, 0x49e) != 0 &&
            (uint16_t)CALL(Monster_Race, side, (GAME_VAR(uint32_t, Battle_State) >> 8) & 7) == 1) {
            uint32_t v = (((GAME_VAR(uint32_t, Battle_State) >> 8) & 7) << 8) | (side & 0xff);
            uint32_t g = CALL(Card_FromKind, 0x49e);
            CALL(Event_Post_Flag, side, g, v, 3);
        }
    }
}
