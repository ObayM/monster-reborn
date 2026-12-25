#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* bumps the 7 bit step counter */
static void StepOn(void)
{
    uint32_t state = Command_State;

    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

/* Activates the card in the picked field slot, one step of the command per run. */
GAME_FN(0x408030, CDECLCALL, void, Command_ActivateOnField, (void)) {
    uint32_t current = Event_Current;
    uint32_t player = ((current & 0xffff) >> 15) & 1;
    uint32_t slot = Event_Arg1;
    Place *place = (Place *)(ADDR(Place_Card) + slot * 0x90 + player * 0xd44);
    uint32_t state = Command_State;
    uint32_t id = place->card.id;

    if (id == 0) {
        Command_State = state & 0xffffbfff;
        return;
    }

    uint32_t step = state & 0x7f;
    if (step > 3)
        return;

    if (step == 0) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardActivated, player, kind);
        StepOn();
        return;
    }

    if (step == 1) {
        /* every effect on the duel field may hold the command back for a while */
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }

        /* a set card is turned over, the flip is shown unless it was already face up */
        uint8_t flags = *(uint8_t *)&place->flags;
        if (!(flags & 2)) {
            uint32_t slot_low = slot & 0xff;
            uint32_t anim = (player & 0xff) | slot_low << 8 | (flags & 1) << 16 | (1 - (flags >> 1 & 1)) << 24;

            CALL_THIS(AT_CardAnim_Start, slot_low << 8, 2, anim);
        }
        StepOn();
        return;
    }

    if (step == 2) {
        place->face_up = 1;

        uint16_t stamp = Place_NextStamp;
        place->stamp = stamp;
        Place_NextStamp = stamp + 1;

        CALL(Place_SetFlag, player, slot, PLACE_FLAG_IN_USE, 1);
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardPlayed, player, kind);
        StepOn();
        return;
    }

    DuelField *screen = DuelField_Instance;
    for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
        if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
            return;
    }
    END_COMMAND();
}
