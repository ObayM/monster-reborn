#include "../decomp.h"

/* processes the pending card/selection step and advances the 7-bit state counter */
typedef struct SharedRef406b20 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} SharedRef406b20;
_Static_assert(offsetof(SharedRef406b20, vtbl) == 0 && offsetof(SharedRef406b20, obj) == 4 &&
               offsetof(SharedRef406b20, next) == 8 && offsetof(SharedRef406b20, prev) == 0xc,
               "SharedRef406b20");

static void StateStep_406b20(void)
{
    uint32_t x = Command_State;
    x = x ^ (((x + 1) ^ x) & 0x7f);
    Command_State = x;
}

GAME_FN(0x406b20, CDECLCALL, void, Command_ShowActivation, (void))
{
    uint8_t *fr = (uint8_t *)guest_frame();

    uint32_t v0 = Event_Current;
    uint32_t esi = (v0 >> 15) & 1;
    uint32_t ebp = CALL(Card_FromKind, v0 >> 16) & 0xffff;

    uint32_t v4 = Event_Arg2;
    uint32_t ebx = v4 & 0xff;
    uint32_t loc = (v4 >> 8) & 0xff;
    uint32_t edi = (v4 >> 16) & 0xffff;

    FIELD(uint32_t, fr, 0x10) = loc;

    if (loc != 0) {
        uint32_t r = CALL(Card_FindLocation, loc);
        edi = 0xffffffff;
        if ((r & 0xff) == esi && ((r >> 8) & 0xff) == ebx)
            edi = r >> 16;
    } else if (ebx == 0xe) {
        uint32_t id = CALL(Card_Kind, ebp);
        if (CALL(Grave_CountKind, esi, id) == 0)
            edi = 0xffffffff;
    }

    uint32_t st = Command_State & 0x7f;

    if (st == 0) {
        if (ebx == 0xe) {
            if (loc != 0) {
                if ((int32_t)edi < 0) {
                    StateStep_406b20();
                    return;
                }
                uint8_t b = *(uint8_t *)(uintptr_t)(ADDR(Player_GraveCount) + (esi & 1) * 0xD44);
                if (edi == (uint32_t)((int32_t)b - 1)) {
                    StateStep_406b20();
                    return;
                }
                CALL(Grave_BringSerialToTop, esi, loc);
            } else {
                uint32_t id = CALL(Card_Kind, ebp);
                if (CALL(Grave_CountKind, esi, id) == 0) {
                    StateStep_406b20();
                    return;
                }
                uint32_t sb = CALL(CardViews_GetPile, esi, 0xe);
                if (*(uint32_t *)(uintptr_t)(sb + 0x10) == ebp) {
                    StateStep_406b20();
                    return;
                }
                CALL(Grave_BringToTop, esi, ebp);
            }
            CALL(Sound_PlayMenu, 7);
            uint32_t sb2 = CALL(CardViews_GetPile, esi, 0xe);
            CALL(Pile_StartNewTop, (void *)(uintptr_t)sb2, ebp);
        }
        StateStep_406b20();
        return;
    } else if (st == 1) {
        if ((CALL(CardViews_AnyMoving, (void *)(uintptr_t)Duel_CardViews) & 0xff) != 0)
            return;
        if (CALL(Card_IsMonster, ebp) != 0) {
            uint32_t id = CALL(Card_Kind, ebp) & 0xffff;
            CALL(Reaction_OnCardPlayed, esi, id);
        }
        StateStep_406b20();
        return;
    } else if (st == 2) {
        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t p = *(uint32_t *)(uintptr_t)(base + 0x132c);
        uint32_t end = *(uint32_t *)(uintptr_t)(base + 0x1330);
        FIELD(uint32_t, fr, 0x14) = p;
        FIELD(uint32_t, fr, 0x18) = base + 0x1330;

        while (p != end) {
            uint32_t obj = *(uint32_t *)(uintptr_t)(p + 4);
            uint32_t vt = *(uint32_t *)(uintptr_t)obj;
            if ((CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), (void *)(uintptr_t)obj) & 0xff) != 0)
                return;
            p = FIELD(uint32_t, fr, 0x14) + 0x10;
            FIELD(uint32_t, fr, 0x14) = p;
            uint32_t ep = FIELD(uint32_t, fr, 0x18);
            end = *(uint32_t *)(uintptr_t)ep;
        }

        SharedRef406b20 *refA = (SharedRef406b20 *)(fr + 0x1c);
        uint32_t o = CALL(CardViews_GetPile, esi, ebx);
        refA->obj = o;
        refA->vtbl = ADDR(CardViewRef_Vtable);
        refA->prev = 0;
        refA->next = 0;

        if (o == 0) {
            uint32_t r = CALL(CardViews_Get, esi, ebx, edi);
            FIELD(uint32_t, fr, 0x18) = r;
            CALL_THIS(*(uint32_t *)(uintptr_t)(refA->vtbl + 4), refA);
            r = FIELD(uint32_t, fr, 0x18);
            refA->obj = r;
            refA->prev = 0;
            refA->next = 0;
            o = r;
        }

        if (o == 0) {
            int32_t sum = (int32_t)ebx + (int32_t)edi;
            if (sum <= 4) {
                uint32_t r = CALL(CardViews_Get, esi, (uint32_t)sum, 0xff);
                CALL_THIS(*(uint32_t *)(uintptr_t)(refA->vtbl + 4), refA);
                refA->obj = r;
                refA->prev = 0;
                refA->next = 0;
                o = r;
            }
        }

        SharedRef406b20 *refB = (SharedRef406b20 *)(fr + 0x2c);

        if (edi != 0xffffffff && o != 0 && *(uint32_t *)(uintptr_t)(o + 0x10) == ebp) {
            uint32_t a = CALL(Mem_Alloc, 0x12c);
            uint32_t v = 0;
            if (a != 0) {
                uint32_t r = CALL(CardView_GetSpot, (void *)(uintptr_t)o,
                                       (uint32_t)(uintptr_t)(fr + 0x10));
                v = CALL(ActivateEffect_Construct, (void *)(uintptr_t)a, ebp, r);
            }

            uint32_t base2 = (uint32_t)DuelField_Instance;
            CALL(SharedRef_InitEffect, refB, 0, 0);
            CALL_THIS(*(uint32_t *)(uintptr_t)(refB->vtbl + 4), refB);
            if (v != 0) {
                refB->obj = v;
                refB->prev = (uint32_t)(uintptr_t)refB;
                refB->next = (uint32_t)(uintptr_t)refB;
            }

            uint32_t end2 = *(uint32_t *)(uintptr_t)(base2 + 0x1330);
            CALL(Vector_InsertEffectRef, (void *)(uintptr_t)(base2 + 0x1328), end2,
                      (uint32_t)(uintptr_t)refB);
            CALL(SharedRef_DestructEffect, refB);
        } else {
            uint32_t a = CALL(Mem_Alloc, 0x134);
            uint32_t v = 0;
            if (a != 0)
                v = CALL(ShowCardEffect_Construct, (void *)(uintptr_t)a, ebp);

            uint32_t base2 = (uint32_t)DuelField_Instance;
            refB->obj = 0;
            refB->vtbl = ADDR(EffectRef_Vtable);
            refB->prev = 0;
            refB->next = 0;
            CALL(SharedRef_Set, refB, v);

            uint32_t end2 = *(uint32_t *)(uintptr_t)(base2 + 0x1330);
            CALL(Vector_InsertEffectRef, (void *)(uintptr_t)(base2 + 0x1328), end2,
                      (uint32_t)(uintptr_t)refB);
            CALL(SharedRef_DestructEffect, refB);
        }

        {
            uint32_t base3 = (uint32_t)DuelField_Instance;
            uint32_t ob = base3 + 0x3c;
            uint32_t vt = *(uint32_t *)(uintptr_t)ob;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x24), (void *)(uintptr_t)ob, ebp);
        }

        {
            uint32_t sx = Command_State;
            refA->vtbl = ADDR(CardViewRef_Vtable);
            sx = sx ^ (((sx + 1) ^ sx) & 0x7f);
            Command_State = sx;
        }

        {
            uint32_t next = refA->next;
            if (next != 0) {
                if (next == (uint32_t)(uintptr_t)refA) {
                    uint32_t obj = refA->obj;
                    if (obj != 0) {
                        uint32_t vt = *(uint32_t *)(uintptr_t)obj;
                        CALL_THIS(*(uint32_t *)(uintptr_t)vt, (void *)(uintptr_t)obj, 1);
                    }
                    return;
                } else {
                    uint32_t prev = refA->prev;
                    *(uint32_t *)(uintptr_t)(next + 0xc) = prev;
                    *(uint32_t *)(uintptr_t)(prev + 0x8) = next;
                    return;
                }
            }
        }
        return;
    } else if (st == 3) {
        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t p = *(uint32_t *)(uintptr_t)(base + 0x132c);
        uint32_t end = *(uint32_t *)(uintptr_t)(base + 0x1330);
        while (p != end) {
            uint32_t obj = *(uint32_t *)(uintptr_t)(p + 4);
            uint32_t vt = *(uint32_t *)(uintptr_t)obj;
            if ((CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), (void *)(uintptr_t)obj) & 0xff) != 0)
                return;
            p += 0x10;
            end = *(uint32_t *)(uintptr_t)(base + 0x1330);
        }
        Command_State &= ~0x4000u;
        return;
    }
    return;
}
