#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* bumps the 7 bit step counter */
static uint32_t StepOn(void)
{
    uint32_t state = Command_State;
    uint32_t next = state ^ (((state + 1) ^ state) & 0x7f);

    Command_State = next;
    return next;
}

/* Fades the duel field, then shows a letter for every card of the Destiny Board lying in the player's spell
 * zones, then waits until the effects are done. */
GAME_FN(0x409ab0, CDECLCALL, uint32_t, Command_ShowDestinyBoard, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t step = Command_State & 0x7f;

    if (step == 0) {
        uint32_t fade = CALL(Mem_Alloc, 0x10);
        if (fade != 0)
            fade = CALL(SceneFade_Construct, fade);

        DuelField *screen = DuelField_Instance;
        SharedRef ref;
        CALL(SharedRef_InitEffect, &ref, 0, 0);
        VCALL(&ref, 4);
        if (fade != 0) {
            ref.obj = (void *)fade;
            ref.prev = &ref;
            ref.next = &ref;
        }
        CALL(Vector_InsertEffectRef, &screen->overlays, screen->overlays.last, &ref);
        CALL(SharedRef_DestructEffect, &ref);
        return StepOn();
    }

    if (step != 1) {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
        }
        return Command_State &= ~0x4000u;
    }

    uint32_t slot = ORIG_STACK(uint32_t, 0x8);      /* whatever earlier calls left there */
    uint16_t spot = (slot & 0xffcb) | 0xa;
    spot = (spot & 0xfffe) | (player & 1);

    uint32_t spell_cards = ADDR(SpellPlace_Card) + SIDE * player;
    for (uint32_t letter = 0; letter < 5; letter++) {
        for (uint32_t zone = 0; zone < 5; zone++) {
            uint32_t id = CALL(Card_FromKind, (uint16_t)DestinyBoard_Cards[letter]);
            if ((uint16_t)id == ((Place *)(spell_cards + zone * 0x90))->card.id) {
                uint32_t found_spot = (slot & 0xffff0000) | (uint16_t)((zone & 0xff) << 6 | (spot & 0xc03f));
                uint32_t effect = CALL(Mem_Alloc, 0x130);
                if (effect != 0)
                    effect = CALL(BoardEffect_Construct, effect, letter, &found_spot, 1);

                DuelField *screen = DuelField_Instance;
                SharedRef ref;
                ref.vtbl = ADDR(EffectRef_Vtable);
                ref.obj = NULL;
                ref.next = NULL;
                ref.prev = NULL;
                CALL_THIS(EffectRef_Vtable[1], &ref);
                if (effect != 0) {
                    ref.obj = (void *)effect;
                    ref.prev = &ref;
                    ref.next = &ref;
                }
                CALL(Vector_InsertEffectRef, &screen->overlays, screen->overlays.last, &ref);
                CALL(SharedRef_DestructEffect, &ref);
                break;
            }
        }
    }
    return StepOn();
}
