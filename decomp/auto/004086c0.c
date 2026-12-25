#include "../cards.h"
#include "../types/field_view.h"

/* sets the duel's terrain from the command's argument and shows it on the field view, which answers whether it has finished */
GAME_FN(0x4086c0, THISCALL, uint32_t, Command_SetTerrain, (void *self)) {
    DUEL.terrain = Event_Arg1;

    FieldView *view = (FieldView *)((uint8_t *)DuelField_Instance + 0x310);
    if (STEP == 0) {
        NEXT_STEP();
        return CALL(FieldView_SetTerrain, view, Event_Arg1);
    }

    /* the field view keeps going until its animation has finished */
    uint32_t vtbl = FIELD(uint32_t, view, 0);
    uint32_t result = CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), view);
    if (result & 0xff)
        return result;
    END_COMMAND();
    return Command_State;
}
