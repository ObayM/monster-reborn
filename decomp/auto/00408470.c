#include "../cards.h"

/* gains life when gain isn't 0, loses it otherwise */
GAME_FN(0x408470, CDECLCALL, void, Command_ChangeLife, (int32_t gain)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t amount = Event_Arg1;
    int battle_damage;
    uint32_t state, field;
    if (gain == 0) amount = (uint32_t)(-(int32_t)amount);
    battle_damage = Event_Arg3 != 0;
    state = Command_State;
    switch (state & 0x7f) {
    case 0:
        field = (uint32_t)DuelField_Instance;
        if (((*(uint8_t *)(field + 0xed8)) | (*(uint8_t *)(field + 0xe98))) == 0) {
            CALL(LifeDisplay_Change, (uint8_t *)((player << 6) + field + 0xe68), amount, 0xffffffff, 1);
            state = Command_State;
        }
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 1: {
        uint32_t base, busy1, busy0;
        field = (uint32_t)DuelField_Instance;
        base = field + 0xe68;
        busy1 = CALL_THIS(((uint32_t *)*(uint32_t *)(base + 0x40))[1], base + 0x40) & 0xff;
        busy0 = CALL_THIS(((uint32_t *)*(uint32_t *)base)[1], base) & 0xff;
        if ((busy1 | busy0) != 0) return;
        if (battle_damage) {
            CALL(Reaction_OnLifeLoss, player, amount);
        }
        state = Command_State;
        Command_State = ((((state + 1) ^ state) & 0x7f) ^ state) & 0xffffc07f;
        return;
    }
    case 2: {
        uint32_t entry, end;
        field = (uint32_t)DuelField_Instance;
        entry = *(uint32_t *)(field + 0x132c);
        if (entry != *(uint32_t *)(field + 0x1330)) {
            do {
                uint32_t object = *(uint32_t *)(entry + 4);
                if ((CALL_THIS(((uint32_t *)*(uint32_t *)object)[1], object) & 0xff) != 0) return;
                entry += 0x10;
                end = *(uint32_t *)(field + 0x1330);
            } while (entry != end);
        }
        /* the state also counts the change along in bits 7 to 12, and goes on once that passes 0x500 */
        state = Command_State;
        state ^= ((((state & 0xffffff80) + 0x80) ^ state) & 0x3f80);
        Command_State = state;
        if ((state & 0x3f80) > 0x500) {
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        }
        return;
    }
    case 3:
        field = (uint32_t)DuelField_Instance;
        CALL(LifeDisplay_Change, (uint8_t *)((player << 6) + field + 0xe68), amount, 0xffffffff, 0);
        state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 4: {
        uint32_t base, busy0, busy1;
        field = (uint32_t)DuelField_Instance;
        base = field + 0xe68;
        busy0 = CALL_THIS(((uint32_t *)*(uint32_t *)base)[1], base) & 0xff;
        busy1 = CALL_THIS(((uint32_t *)*(uint32_t *)(base + 0x40))[1], base + 0x40) & 0xff;
        if ((busy0 | busy1) == 0) {
            CALL(DuelField_UpdateMusic);
            END_COMMAND();
        }
        return;
    }
    default:
        return;
    }
}
