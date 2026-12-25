#include "../decomp.h"

typedef struct Mgr {
    uint8_t pad0[0x132c];
    uint32_t vecBegin; /* 0x132c */
    uint32_t vecEnd;   /* 0x1330 */
} Mgr;

typedef struct VecEntry {
    uint32_t f00; /* 0x00 */
    uint32_t obj; /* 0x04 */
    uint32_t f08; /* 0x08 */
    uint32_t f0c; /* 0x0c */
} VecEntry;

typedef struct SlotEntry {
    uint8_t pad0[0x10];
    uint32_t field10; /* 0x10 */
    uint8_t pad14[0x0c];
    uint8_t field20;  /* 0x20 */
} SlotEntry;

typedef struct Obj18 {
    uint32_t vtbl;    /* 0x00 */
    uint8_t flag4;    /* 0x04 */
    uint8_t pad5[0x0b];
    uint32_t f10;     /* 0x10 */
    uint32_t f14;     /* 0x14 */
} Obj18;

typedef struct RefNode16 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} RefNode16;

_Static_assert(offsetof(Mgr, vecBegin) == 0x132c && offsetof(Mgr, vecEnd) == 0x1330, "Mgr");
_Static_assert(sizeof(VecEntry) == 0x10 && offsetof(VecEntry, obj) == 0x04, "VecEntry");
_Static_assert(offsetof(SlotEntry, field10) == 0x10 && offsetof(SlotEntry, field20) == 0x20, "SlotEntry");
_Static_assert(sizeof(Obj18) == 0x18 && offsetof(Obj18, vtbl) == 0 && offsetof(Obj18, flag4) == 4 &&
               offsetof(Obj18, f10) == 0x10 && offsetof(Obj18, f14) == 0x14, "Obj18");
_Static_assert(sizeof(RefNode16) == 0x10 && offsetof(RefNode16, vtbl) == 0 && offsetof(RefNode16, obj) == 4 &&
               offsetof(RefNode16, next) == 8 && offsetof(RefNode16, prev) == 0xc, "RefNode16");

/* state-machine step driven by the encoded state word at Command_State */
GAME_FN(0x409d00, CDECLCALL, void, Command_ShowExodia, (void)) {
    uint32_t g = Command_State;
    uint32_t idx = (Event_Current & 0xffffu) >> 15;

    switch (g & 0x7fu) {
    case 0:
        if ((g & 0x3f80u) == 0) {
            CALL(Duel_PlayNullCue, idx);
        }
        {
            uint32_t v = Command_State;
            v ^= ((v + 1) ^ v) & 0x7fu;
            Command_State = v;
        }
        return;

    case 1: {
        Mgr *m = (Mgr *)(uint32_t)DuelField_Instance;
        uint32_t r = CALL(EffectList_AnyBusy, (uint8_t *)m + 0x1324);
        if ((uint8_t)r != 0) return;
        uint32_t v = Command_State;
        v ^= ((v + 1) ^ v) & 0x7fu;
        Command_State = v;
        return;
    }

    case 2: {
        if ((g & 0x780u) == 0) {
            uint32_t base = Duel_CardViews;
            uint32_t entryp = base + idx * 0x460u;
            uint32_t start = *(uint32_t *)(entryp + 4);
            int32_t count;
            if (start == 0) {
                count = 0;
            } else {
                count = (int32_t)(*(uint32_t *)(entryp + 8) - start) >> 4;
            }
            if (count > 0) {
                int32_t i;
                for (i = 0; i < count; i++) {
                    uint32_t ent = CALL(CardViews_Get, idx, 0xbu, (uint32_t)i);
                    SlotEntry *se = (SlotEntry *)ent;
                    uint32_t gs = Command_State;
                    uint32_t sel = (gs >> 11) & 7u;
                    uint16_t word = *(uint16_t *)(ADDR(Exodia_Pieces) + sel * 4u);
                    uint32_t saved = se->field10;
                    uint32_t arg = (ent & 0xffff0000u) | (uint32_t)word;
                    uint32_t r = CALL(Card_FromKind, arg) & 0xffffu;
                    if (saved == r) {
                        se->field20 = 0;
                        uint32_t p = CALL(Mem_Alloc, 0x24u);
                        uint32_t obj;
                        if (p != 0) {
                            obj = CALL(CardFadeEffect_Construct, (void *)p, ent);
                        } else {
                            obj = 0;
                        }
                        Mgr *m = (Mgr *)(uint32_t)DuelField_Instance;
                        RefNode16 local;
                        CALL(SharedRef_InitEffect, &local, 0, 0);
                        CALL(SharedRef_Set, &local, obj);
                        uint32_t pos = m->vecEnd;
                        CALL(Vector_InsertEffectRef, (uint8_t *)m + 0x1328, pos, (uint32_t)&local);
                        CALL(SharedRef_DestructEffect, &local);
                        break;
                    }
                }
            }
        }
        {
            uint32_t v = Command_State;
            v ^= (((v & 0xffffff80u) + 0x80u) ^ v) & 0x3f80u;
            Command_State = v;
            if ((v & 0x3f80u) >= 0x2800u) {
                v ^= ((v + 1) ^ v) & 0x7fu;
                Command_State = v;
            }
        }
        return;
    }

    case 3: {
        Mgr *m = (Mgr *)(uint32_t)DuelField_Instance;
        VecEntry *cur = (VecEntry *)m->vecBegin;
        VecEntry *end = (VecEntry *)m->vecEnd;
        if (cur != end) {
            for (;;) {
                uint32_t obj = cur->obj;
                uint32_t vt = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)(vt + 4);
                if ((uint8_t)CALL_THIS(fn, (void *)obj) != 0) return;
                end = (VecEntry *)m->vecEnd;
                cur++;
                if (cur == end) break;
            }
        }
        uint32_t p = CALL(Mem_Alloc, 0x18u);
        uint32_t obj2;
        if (p != 0) {
            CALL(ScreenObject_Construct, (void *)p, 1);
            Obj18 *o = (Obj18 *)p;
            o->f10 = 0;
            o->f14 = 0;
            o->vtbl = ADDR(SoundCue_Vtable);
            o->flag4 = 0;
            obj2 = p;
        } else {
            obj2 = 0;
        }
        m = (Mgr *)(uint32_t)DuelField_Instance;
        {
            RefNode16 local;
            CALL(SharedRef_InitEffect, &local, 0, 0);
            CALL(SharedRef_Set, &local, obj2);
            uint32_t pos = m->vecEnd;
            CALL(Vector_InsertEffectRef, (uint8_t *)m + 0x1328, pos, (uint32_t)&local);
            CALL(SharedRef_DestructEffect, &local);
        }
        {
            uint32_t v = Command_State;
            v ^= ((v + 1) ^ v) & 0x7fu;
            Command_State = v;
        }
        return;
    }

    case 4: {
        Mgr *m = (Mgr *)(uint32_t)DuelField_Instance;
        VecEntry *cur = (VecEntry *)m->vecBegin;
        VecEntry *end = (VecEntry *)m->vecEnd;
        if (cur != end) {
            for (;;) {
                uint32_t obj = cur->obj;
                uint32_t vt = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)(vt + 4);
                if ((uint8_t)CALL_THIS(fn, (void *)obj) != 0) return;
                end = (VecEntry *)m->vecEnd;
                cur++;
                if (cur == end) break;
            }
        }
        {
            uint32_t v = Command_State;
            v ^= ((v + 1) ^ v) & 0x7fu;
            Command_State = v;
        }
        return;
    }

    case 5: {
        uint32_t p = CALL(Mem_Alloc, 0xbcu);
        uint32_t obj;
        if (p != 0) {
            obj = CALL(ExodiaEffect_Construct, (void *)p);
        } else {
            obj = 0;
        }
        Mgr *m = (Mgr *)(uint32_t)DuelField_Instance;
        RefNode16 local;
        local.obj = 0;
        local.vtbl = ADDR(EffectRef_Vtable);
        local.prev = 0;
        local.next = 0;
        CALL(SharedRef_Set, &local, obj);
        uint32_t pos = m->vecEnd;
        CALL(Vector_InsertEffectRef, (uint8_t *)m + 0x1328, pos, (uint32_t)&local);
        CALL(SharedRef_DestructEffect, &local);
        {
            uint32_t v = Command_State;
            v ^= ((v + 1) ^ v) & 0x7fu;
            Command_State = v;
        }
        return;
    }

    case 6: {
        Mgr *m = (Mgr *)(uint32_t)DuelField_Instance;
        VecEntry *cur = (VecEntry *)m->vecBegin;
        VecEntry *end = (VecEntry *)m->vecEnd;
        if (cur != end) {
            for (;;) {
                uint32_t obj = cur->obj;
                uint32_t vt = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)(vt + 4);
                if ((uint8_t)CALL_THIS(fn, (void *)obj) != 0) return;
                end = (VecEntry *)m->vecEnd;
                cur++;
                if (cur == end) break;
            }
        }
        {
            uint32_t v = Command_State;
            v &= 0xffffbfffu;
            Command_State = v;
        }
        return;
    }

    default:
        return;
    }
}
