#include "../types/chain.h"
#include "../types/cursor.h"

/* The step number lives in the high byte of Ask_CostStep; the low byte is carried along unchanged. */
static uint16_t NextCostStep(uint16_t state) {
    uint32_t high = ((uint32_t)state & 0xff00) + 0x100;
    return (uint16_t)(high ^ ((uint32_t)state & 0x00ff));
}

/* The cost of Axe of Despair: one of that player's monsters is offered as tribute. */
GAME_FN(0x57c6e0, CDECLCALL, int32_t, Cost_AxeOfDespair, (Effect *effect)) {
    uint16_t flags = effect->from;
    if ((flags & 0x3000) != 0x2000)
        return 1;

    uint16_t state = Ask_CostStep;
    uint32_t phase = (uint32_t)state >> 8;

    if (phase == 1) {
        if (Dialog_Answer == 0)
            return -1;
        Ask_CostStep = NextCostStep(Ask_CostStep);
        return 0;
    }

    if (phase == 2) {
        CALL(Question_Tribute, (uint32_t)(flags & 1), 0xffff, 1);
        Ask_CostStep = NextCostStep(Ask_CostStep);
        return 0;
    }

    if (phase != 0)
        return 1;

    if (CALL(Field_CountTributes, (uint32_t)(flags & 1), 0xffffffff) == 0)
        return -1;

    int found = 0;
    uint32_t triggers = Trigger_State;

    if ((triggers & 0x7f00) != 0) {
        int32_t i = 0;
        for (;;) {
            uint8_t kind = CHAIN_STATE.trigger_kinds[i];
            uint16_t old_flags = effect->from;
            effect->from = (uint16_t)(((uint32_t)(kind & 0x3f) << 6) | ((uint32_t)old_flags & 0xf03f));

            kind = CHAIN_STATE.trigger_kinds[i];
            if (kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE) {
                uint32_t serial = CHAIN_STATE.trigger_places[i] & 0xff;
                uint32_t card_id = CALL(Card_IdFromSerial, serial);
                if ((uint32_t)effect->id == card_id)
                    found = 1;
            }

            triggers = Trigger_State;
            i++;
            if (!(i < (int32_t)((triggers >> 8) & 0x7f)))
                break;
        }
    }

    if (!found) {
        uint32_t seats = Duel_Seats;
        uint32_t computer = (((seats >> 1) & 3) >> (uint32_t)(effect->from & 1)) & 1;
        if ((~computer & 1) != 0)
            CALL(Dialog_SetText, 0x107);
        return -1;
    }

    uint32_t seats = Duel_Seats;
    uint32_t computer = (((seats >> 1) & 3) >> (uint32_t)(effect->from & 1)) & 1;
    if (computer == 0) {
        uint32_t name = CALL(Card_Name, (uint32_t)effect->id);
        uint8_t *buf = (uint8_t *)guest_frame() + 0xc;
        CALL(Format_ExpandString, buf, 0x17, name);
        CALL(Dialog_SetText, buf);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
    } else {
        uint32_t count = CALL(Field_CountMonsters, (uint32_t)(effect->from & 1));
        Dialog_Answer = ((int32_t)count > 1) ? 1 : 0;
    }

    Ask_CostStep = NextCostStep(Ask_CostStep);
    return 0;
}
