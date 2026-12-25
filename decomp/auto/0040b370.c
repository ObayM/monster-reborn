#include "../cards.h"

/* periodic per-cell state machine: promotes a cell's stage counter and drives the slot entry update */
GAME_FN(0x40b370, CDECLCALL, void, Command_SetCardStage, (void)) {
    uint32_t player = PLAYER;
    uint32_t place = ARG(1);
    Place *slot = PLACE_OF(player, place);

    uint32_t stage = slot->turns_left;
    uint32_t count = Event_Arg2 & 0xffffu;
    uint32_t new_stage = (stage == 0 || (int32_t)stage > (int32_t)count) ? count : stage;

    if (slot->card.id == 0) {
        Command_State &= 0xffffbfffu;
        return;
    }

    switch (STEP) {
    case 0: {
        uint32_t entry = CALL(CardViews_Get, player, place, 0);
        if (entry != 0) {
            slot->turns_left = new_stage;
            FIELD(uint32_t, entry, 0x18) = 4;
            FIELD(uint32_t, entry, 0x1c) = 0x200;
        }
        NEXT_STEP();
        break;
    }
    case 1:
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xffu) == 0) Command_State &= 0xffffbfffu;
        break;
    }
}
