#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

typedef struct {
    uint8_t unknown_00[0x0c];
    volatile uint32_t zone;     /* 0x0c  later the spot of the arrival animation */
    uint32_t card;              /* 0x10 */
    volatile uint32_t face_up;  /* 0x14 */
    volatile uint32_t defense;  /* 0x18  later the spot of the summon effect */
    SharedRef ref;              /* 0x1c */
} SpecialSummonFrame;

/* Places the special summoned card, shows its arrival, then waits for the field's effects to finish. */
GAME_FN(0x40a3c0, CDECLCALL, uint32_t, Command_SpecialSummon, (void)) {
    SpecialSummonFrame *frame = (SpecialSummonFrame *)guest_frame();
    uint32_t how = ((uint8_t *)&Event_Arg1)[1];
    uint32_t current = Event_Current;
    uint32_t zone = how >> 4;
    uint32_t defense = (how >> 1) & 1;
    uint32_t face_up = how & 1;
    frame->zone = zone;
    frame->defense = defense;
    frame->face_up = face_up;
    uint32_t card = (uint32_t)Event_Arg3 << 16 | (Event_Arg2 & 0xffff);
    frame->card = card;
    uint32_t player = (current >> 15) & 1;
    uint32_t found = CALL(Card_FromKind, card & 0xfff);
    frame->card = (frame->card & 0xfffff000) | (found & 0xfff);
    uint32_t id = frame->card & 0xfff;

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;
    if (step > 3)
        return step;

    switch (step) {
    case 0: {
        uint32_t put_zone = frame->zone;
        uint32_t put_defense = frame->defense;
        uint32_t put_face_up = frame->face_up;
        CALL(Place_PutMonster, player, put_zone, &frame->card, put_defense, put_face_up);

        uint32_t placed_zone = frame->zone;
        uint32_t state_at = ADDR(Place_State) + placed_zone * sizeof(Place) + (player & 1) * sizeof(Player);
        GAME_VAR(uint32_t, state_at) |= (1u << PLACE_FLAG_SPECIAL_SUMMONED) | (1u << PLACE_FLAG_POSITION_LOCKED);

        Card *placed = (Card *)CALL(Card_At, player, placed_zone, 0);
        uint16_t *summons = &COUNT(player, 2);
        Card stamped = *placed;
        uint32_t serial = *(uint8_t *)summons;
        uint32_t face = *(volatile uint8_t *)&frame->face_up;
        stamped.copy = serial;
        *placed = stamped;
        ++*summons;

        uint32_t sideways = *(volatile uint8_t *)&frame->defense;
        uint32_t lying = ((face << 1) | (sideways & 1)) & 0xff;
        uint32_t spot = lying << 8 | *(volatile uint8_t *)&frame->zone;
        *(uint16_t *)&frame->defense = spot << 6 | (player & 1);

        uint32_t effect = CALL(Mem_Alloc, 0x188);
        if (effect != 0)
            effect = CALL(SpSummonEffect_Construct, effect, id, (uint16_t *)&frame->defense);

        DuelField *screen = DuelField_Instance;
        volatile SharedRef *ref = &frame->ref;
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL(SharedRef_Set, &frame->ref, effect);
        uint8_t *last = screen->overlays.last;
        CALL(Vector_InsertEffectRef, &screen->overlays, last, &frame->ref);
        CALL(SharedRef_DestructEffect, &frame->ref);

        DuelField *now = DuelField_Instance;
        VCALL(now->card_panel, 0x24, id);

        uint32_t next = Command_State & 0xffffc07f;
        next ^= ((next + 1) ^ next) & 0x7f;
        Command_State = next;
        return next;
    }
    case 1: {
        /* bits 7 to 13 count 8 calls */
        uint32_t counted = state ^ ((((state & ~0x7f) + 0x80) ^ state) & 0x3f80);
        Command_State = counted;
        if ((counted & 0x3f80) >= 0x400) {
            uint32_t next = counted & 0xffffc07f;
            Command_State = next ^ (((next + 1) ^ next) & 0x7f);
        }
        return counted & 0x3f80;
    }
    case 2: {
        uint32_t lying = (((uint8_t)face_up << 1) | (defense & 1)) & 0xff;
        uint32_t spot = lying << 8 | (uint8_t)zone;
        *(uint16_t *)&frame->zone = spot << 6 | (player & 1);

        CALL(CardAnim_Summon, id, (uint16_t *)&frame->zone);

        uint32_t next = Command_State;
        next ^= ((next + 1) ^ next) & 0x7f;
        Command_State = next;
        return next;
    }
    default: {
        DuelField *screen = DuelField_Instance;
        uint32_t entry = FIELD(uint32_t, screen, 0x132c);    /* overlays.first */
        uint32_t end = FIELD(uint32_t, screen, 0x1330);      /* overlays.last */
        if (entry == end) {
            END_COMMAND();
            return end;
        }
        for (;;) {
            uint32_t effect = GAME_VAR(uint32_t, entry + 4);
            uint32_t busy = VCALL(effect, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
            end = FIELD(uint32_t, screen, 0x1330);
            entry += sizeof(SharedRef);
            if (entry == end)
                break;
        }
        END_COMMAND();
        return end;
    }
    }
}
