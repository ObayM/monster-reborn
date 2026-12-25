#include "../cards.h"
#include "../types/duel_field.h"
#include "../types/life_display.h"

/* the life display of one player on the duel screen */
static LifeDisplay *life_display(DuelField *field, uint32_t player) {
    return (LifeDisplay *)((uint8_t *)field + 0xe68 + player * 0x40);
}

/* gains life when gain isn't 0, loses it otherwise */
GAME_FN(0x408470, CDECLCALL, void, Command_ChangeLife, (int32_t gain)) {
    uint32_t player = PLAYER;
    uint32_t amount = Event_Arg1;
    int battle_damage = Event_Arg3 != 0;
    DuelField *field = DuelField_Instance;
    if (gain == 0) amount = (uint32_t)(-(int32_t)amount);
    switch (STEP) {
    case 0:
        /* begin the change unless one of the two displays is still busy with an earlier one */
        if ((FIELD(uint8_t, life_display(field, 1), 0x30) | FIELD(uint8_t, life_display(field, 0), 0x30)) == 0) {
            CALL(LifeDisplay_Change, life_display(field, player), amount, 0xffffffff, 1);
        }
        NEXT_STEP();
        return;
    case 1: {
        uint32_t busy1 = VCALL(life_display(field, 1), 0x04) & 0xff;
        uint32_t busy0 = VCALL(life_display(field, 0), 0x04) & 0xff;
        if ((busy1 | busy0) != 0) return;
        if (battle_damage) CALL(Reaction_OnLifeLoss, player, amount);
        uint32_t state = Command_State;
        /* on to the next step, dropping the end flag and anything in bits 7 to 12 */
        Command_State = ((((state + 1) ^ state) & 0x7f) ^ state) & 0xffffc07f;
        return;
    }
    case 2: {
        /* wait until every effect still being shown has finished: one shared ref each, object at ->obj */
        Vector *effects = &FIELD(Vector, field, 0x1328);
        for (SharedRef *entry = (SharedRef *)effects->first; entry != (SharedRef *)effects->last; entry++) {
            if ((VCALL(entry->obj, 0x04) & 0xff) != 0) return;
        }
        /* the state also counts the change along in bits 7 to 12, and goes on once that passes 0x500 */
        uint32_t state = Command_State;
        state ^= ((((state & 0xffffff80) + 0x80) ^ state) & 0x3f80);
        Command_State = state;
        if ((state & 0x3f80) > 0x500) {
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        }
        return;
    }
    case 3:
        CALL(LifeDisplay_Change, life_display(field, player), amount, 0xffffffff, 0);
        NEXT_STEP();
        return;
    case 4: {
        uint32_t busy0 = VCALL(life_display(field, 0), 0x04) & 0xff;
        uint32_t busy1 = VCALL(life_display(field, 1), 0x04) & 0xff;
        if ((busy0 | busy1) == 0) {
            CALL(DuelField_UpdateMusic);
            END_COMMAND();
        }
        return;
    }
    }
}
