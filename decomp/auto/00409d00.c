#include "../types/duel.h"
#include "../types/std.h"

typedef struct Mgr {
    uint8_t pad0[0x1328];
    Vector effects;     /* 0x1328  shared refs to the effects on the field */
} Mgr;

typedef struct SlotEntry {
    uint8_t pad0[0x10];
    uint32_t card_id;   /* 0x10 */
    uint8_t pad14[0x0c];
    uint8_t unknown20;  /* 0x20 */
} SlotEntry;

_Static_assert(offsetof(Mgr, effects) == 0x1328, "Mgr");
_Static_assert(offsetof(SlotEntry, card_id) == 0x10 && offsetof(SlotEntry, unknown20) == 0x20, "SlotEntry");

static void ShowExodia_AdvanceStep(void)
{
    uint32_t state = Command_State;
    state ^= ((state + 1) ^ state) & 0x7fu;
    Command_State = state;
}

/* lets every effect on the field run once, in vector order; true while one of them still has work */
static int Field_EffectsBusy(Mgr *mgr)
{
    SharedRef *node = (SharedRef *)mgr->effects.first;
    SharedRef *end = (SharedRef *)mgr->effects.last;

    while (node != end) {
        void *object = node->obj;
        if ((uint8_t)VCALL(object, 4)) return 1;
        end = (SharedRef *)mgr->effects.last;   /* an effect may have put another one in the vector */
        node++;
    }
    return 0;
}

/* keeps an effect on the field as a new shared ref */
static void Field_KeepEffect(Mgr *mgr, uint32_t effect)
{
    SharedRef node;

    CALL(SharedRef_InitEffect, &node, 0, 0);
    CALL(SharedRef_Set, &node, effect);
    CALL(Vector_InsertEffectRef, &mgr->effects, mgr->effects.last, &node);
    CALL(SharedRef_DestructEffect, &node);
}

/* the exodia win, step by step: fades for the pieces in hand, then the sound cue */
GAME_FN(0x409d00, CDECLCALL, void, Command_ShowExodia, (void)) {
    uint32_t state = Command_State;
    uint32_t player = (Event_Current & 0xffffu) >> 15;

    switch (state & 0x7f) {
    case 0:
        if ((state & 0x3f80u) == 0) CALL(Duel_PlayNullCue, player);
        ShowExodia_AdvanceStep();
        return;

    case 1:
        if ((uint8_t)CALL(EffectList_AnyBusy, (uint8_t *)(uintptr_t)DuelField_Instance + 0x1324)) return;
        ShowExodia_AdvanceStep();
        return;

    case 2: {
        /* a fade on each exodia piece in hand, one piece every 16 frames of the counter in bits 7..13 */
        if ((state & 0x780u) == 0) {
            Vector *views = (Vector *)(uintptr_t)(Duel_CardViews + player * 0x460u);
            uint8_t *first = views->first;
            int32_t count = 0;

            if (first) count = (int32_t)(views->last - first) >> 4;
            for (int32_t i = 0; i < count; i++) {
                uint32_t entry = CALL(CardViews_Get, player, PLACE_HAND, i);
                uint32_t current = Command_State;
                uint32_t piece = (current >> 11) & 7;
                uint16_t kind = *(uint16_t *)&Exodia_Pieces[piece];
                SlotEntry *slot = (SlotEntry *)(uintptr_t)entry;
                uint32_t card_id = slot->card_id;
                uint32_t packed = (entry & 0xffff0000u) | kind;

                if (card_id != (CALL(Card_FromKind, packed) & 0xffffu)) continue;

                slot->unknown20 = 0;
                uint32_t effect = 0;
                uint32_t mem = CALL(Mem_Alloc, 0x24);
                if (mem != 0) effect = CALL(CardFadeEffect_Construct, (void *)(uintptr_t)mem, entry);
                Field_KeepEffect((Mgr *)(uintptr_t)DuelField_Instance, effect);
                break;
            }
        }

        /* count a frame in bits 7..13 of the state, on to the next step after 0x50 of them */
        uint32_t v = Command_State;
        v ^= (((v & 0xffffff80u) + 0x80u) ^ v) & 0x3f80u;
        Command_State = v;
        if ((v & 0x3f80u) >= 0x2800u) {
            v ^= ((v + 1) ^ v) & 0x7fu;
            Command_State = v;
        }
        return;
    }

    case 3: {
        Mgr *mgr = (Mgr *)(uintptr_t)DuelField_Instance;
        if (Field_EffectsBusy(mgr)) return;

        uint32_t cue = CALL(Mem_Alloc, 0x18);
        if (cue != 0) {
            CALL(ScreenObject_Construct, (void *)(uintptr_t)cue, 1);
            FIELD(uint32_t, cue, 0x10) = 0;
            FIELD(uint32_t, cue, 0x14) = 0;
            FIELD(uint32_t, cue, 0) = ADDR(SoundCue_Vtable);
            FIELD(uint8_t, cue, 4) = 0;
        }
        Field_KeepEffect((Mgr *)(uintptr_t)DuelField_Instance, cue);
        ShowExodia_AdvanceStep();
        return;
    }

    case 4:
        if (Field_EffectsBusy((Mgr *)(uintptr_t)DuelField_Instance)) return;
        ShowExodia_AdvanceStep();
        return;

    case 5: {
        uint32_t effect = 0;
        uint32_t mem = CALL(Mem_Alloc, 0xbc);
        if (mem != 0) effect = CALL(ExodiaEffect_Construct, (void *)(uintptr_t)mem);

        Mgr *mgr = (Mgr *)(uintptr_t)DuelField_Instance;
        SharedRef node;
        node.obj = NULL;
        node.vtbl = ADDR(EffectRef_Vtable);
        node.prev = NULL;
        node.next = NULL;
        CALL(SharedRef_Set, &node, effect);
        CALL(Vector_InsertEffectRef, &mgr->effects, mgr->effects.last, &node);
        CALL(SharedRef_DestructEffect, &node);
        ShowExodia_AdvanceStep();
        return;
    }

    case 6: {
        if (Field_EffectsBusy((Mgr *)(uintptr_t)DuelField_Instance)) return;
        uint32_t v = Command_State;
        v &= 0xffffbfffu;
        Command_State = v;
        return;
    }

    default:
        return;
    }
}
