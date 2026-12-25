#include "../types/chain.h"
#include "../types/cursor.h"

/* moves Ask_CostStep on to its next step, the step lives in its high byte */
static void NextCostStep(uint32_t old_state)
{
    Ask_CostStep = (uint16_t)(((old_state & 0xff00) + 0x100) ^ (old_state & 0xff));
}

/* Horn of Light and Malevolent Nuzzler, 500 to go back on top of the deck */
GAME_FN(0x57c910, CDECLCALL, uint32_t, Cost_PayForDeckTop, (Effect *effect))
{
    uint16_t from = effect->from;
    if ((from & 0x3000) != 0x2000)      /* only an effect that comes by itself pays this */
        return 1;

    uint16_t cost_state = CHAIN_STATE.cost_step;

    switch (cost_state >> 8) {
    case 0: {
        if (PLAYER_OF(from & 1)->life <= 500)
            return 0;

        uint32_t found = 0;
        for (uint32_t i = 0; i < CHAIN_STATE.trigger_count; i++) {
            uint8_t kind = CHAIN_STATE.trigger_kinds[i];
            effect->index = kind;       /* the trigger this cost answers */
            kind = CHAIN_STATE.trigger_kinds[i];
            if ((kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE)
                && CALL(Card_IdFromSerial, CHAIN_STATE.trigger_places[i] & 0xff) == effect->id)
                found = 1;
        }

        if (found) {
            if (IS_COMPUTER(effect->from & 1)) {
                Dialog_Answer = 1;
            } else {
                char text[256] = {0};
                uint32_t name = CALL(Card_Name, effect->id);
                CALL(Format_ExpandString, text, 0x18, name);
                CALL(Dialog_SetText, text);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            }
            NextCostStep(CHAIN_STATE.cost_step);
            return 0;
        }

        if (!IS_COMPUTER(effect->from & 1))
            CALL(Dialog_SetText, 0x107);
        return 0xffffffff;
    }
    case 1:
        if (Dialog_Answer == 0)
            return 0xffffffff;
        NextCostStep(cost_state);
        return 0;
    case 2:
        CALL(Player_PayLife, from & 1, 500);
        NextCostStep(CHAIN_STATE.cost_step);
        return 0;
    }
    return 1;
}
