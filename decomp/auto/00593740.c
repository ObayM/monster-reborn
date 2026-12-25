#include "../types/chain.h"
#include "../types/cursor.h"

static uint32_t Computer_Plays(uint32_t player)
{
    return ((Duel_Seats >> 1) & 3) >> (player & 1) & 1;
}

/* the step is the low byte, but the whole word is written */
static void Ask_MoveStep(uint8_t step, int by)
{
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((uint8_t)(step + by) ^ step);
}

/* Waits until this Chimera was destroyed in battle or left the table, then asks whether to use it */
GAME_FN(0x593740, CDECLCALL, uint32_t, Ask_Chimera, (volatile Effect *effect, uint32_t arg2)) {
    uint8_t step = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

    if (step != 0) {
        if (step != 1) {
            /* the later steps belong to the grave card question this one hands over to */
            Ask_MoveStep(step, -2);
            if (CALL(Ask_GraveCard, effect, arg2) != 0)
                return 1;
            Ask_MoveStep(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)), 2);
            return 0;
        }
        if (Dialog_Answer == 0)
            return 0xffffffff;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((uint8_t)(step + 1) ^ step);
        return 0;
    }

    uint32_t found = 0;
    uint32_t i = 0;
    if ((Trigger_State & 0x7f00) != 0) {
        do {
            uint8_t answered = *(volatile uint8_t *)(ADDR(Trigger_Kinds) + i);
            effect->from = (uint16_t)((effect->from & 0xf03f) | (uint16_t)((answered & 0x3f) << 6));
            uint8_t kind = *(volatile uint8_t *)(ADDR(Trigger_Kinds) + i);
            if (kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE) {
                uint32_t serial = *(volatile uint32_t *)(ADDR(Trigger_Places) + i * 4) & 0xff;
                uint32_t id = CALL(Card_IdFromSerial, serial);
                if ((uint32_t)effect->id == id)
                    found = 1;
            }
            i++;
        } while ((int32_t)i < (int32_t)((Trigger_State >> 8) & 0x7f));
    }

    if (found != 0) {
        if (!Computer_Plays(FIELD(volatile uint8_t, effect, 2))) {
            CALL(Dialog_SetText, 0x2f);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        } else {
            Dialog_Answer = 1;
        }
        Ask_MoveStep(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)), 1);
        return 0;
    }

    if (!Computer_Plays(FIELD(volatile uint8_t, effect, 2)))
        CALL(Dialog_SetText, 0x107);
    return 0xffffffff;
}
