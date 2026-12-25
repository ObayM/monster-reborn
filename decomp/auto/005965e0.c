#include "../types/chain.h"

/* Beast of Gilfer: watches the posted triggers for its own, then picks an opposing monster to sit
 * on as an equip card */
/* the game reads these from memory every time */
#define NOW(value) (*(volatile __typeof__(value) *)&(value))
#define STEP_WORD GAME_VAR(uint16_t, ADDR(Ask_TargetStep))
#define EFFECT_PLAYER(effect) (FIELD(volatile uint8_t, effect, 2) & 1)

static inline int Gilfer_IsComputer(uint32_t player) {
    return (((NOW(Duel_Seats) >> 1) & 3) >> player & 1) != 0;
}

/* Beast of Gilfer: asks for the opposing monster it sits on as an equip card */
GAME_FN(0x5965e0, CDECLCALL, int32_t, Ask_BeastOfGilfer, (Effect *effect)) {
    char text[256] = {0};
    uint8_t state = (uint8_t)NOW(STEP_WORD);

    if (state == 0) {
        /* did the card itself just go to the graveyard? Each trigger is put into effect->index on the way */
        int found = 0;
        int32_t i = 0;
        FIELD(volatile uint16_t, effect, 4) &= 0x1fff;     /* target_count = 0 */
        if ((NOW(GAME_VAR(uint32_t, ADDR(Trigger_State))) & 0x7f00) != 0) {
            do {
                uint8_t trigger = NOW(CHAIN_STATE.trigger_kinds[i]);
                uint16_t from = FIELD(volatile uint16_t, effect, 2);
                FIELD(volatile uint16_t, effect, 2) = (uint16_t)((from & 0xf03f) | (trigger & 0x3f) << 6);
                uint8_t kind = NOW(CHAIN_STATE.trigger_kinds[i]);
                if (kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE) {
                    uint32_t id = CALL(Card_IdFromSerial, NOW(*(uint8_t *)&CHAIN_STATE.trigger_places[i]));
                    if (FIELD(volatile uint16_t, effect, 0) == id)
                        found = 1;
                } else if (kind == TRIGGER_DECK_TO_GRAVE || kind == TRIGGER_DISCARDED
                           || kind == TRIGGER_HAND_TO_GRAVE) {
                    found = 1;
                }
                i++;
            } while (i < (int32_t)((NOW(GAME_VAR(uint32_t, ADDR(Trigger_State))) >> 8) & 0x7f));
        }
        if (found) {
            if ((int32_t)CALL(Field_FindFreeSpellZone, EFFECT_PLAYER(effect)) == -1)
                return -1;
            if (CALL(Effect_CountTargets, effect) == 0)
                return -1;
            uint8_t step = (uint8_t)NOW(STEP_WORD);
            NOW(STEP_WORD) ^= (uint8_t)((uint8_t)(step + 1) ^ step);
            return 0;
        }
        uint32_t computer = (NOW(Duel_Seats) >> 1) & 3;
        uint32_t player = EFFECT_PLAYER(effect);
        if (((uint16_t)(computer >> (player & 31)) & 1) == 0)
            CALL(Dialog_SetText, STR(0x107, "Missed your chance! Cannot activate effect."));
        return -1;
    } else if (state == 1) {
        uint32_t player = NOW(effect->from) & 1;
        if (!Gilfer_IsComputer(player)) {
            uint32_t name = CALL(Card_Name, FIELD(volatile uint16_t, effect, 0));
            CALL(Format_ExpandString, text, 0x42, name);
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, 1, 0);
            uint8_t step = (uint8_t)NOW(STEP_WORD);
            NOW(STEP_WORD) ^= (uint8_t)((uint8_t)(step + 1) ^ step);
            return 0;
        }
        int32_t place = CALL(Cpu_PickEquipTarget, effect, 1 - player, 0xffffffff, 1);
        if (place < 0)
            return -1;
        uint32_t other = 1 - EFFECT_PLAYER(effect);
        uint16_t card = NOW(*(uint16_t *)&PLAYER_OF(other)->places[place].card);
        if ((uint16_t)CALL(Card_Kind, card & 0xfff) == KIND_GEARFRIED_THE_IRON_KNIGHT)
            return -1;
        CALL(Effect_AddTarget, effect, 1 - EFFECT_PLAYER(effect), place);
        return 1;
    } else if (state == 2) {
        if (NOW(Dialog_Answer) == 0)
            return -1;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) != 0) {
            uint32_t player = NOW(Cursor_Player);
            uint32_t place = NOW(Cursor_Place) + NOW(Cursor_Index);
            if (CALL(Effect_IsTarget, effect, player, place) != 0
                && CALL(Ask_ConfirmTarget, effect, player, place) != 0) {
                CALL(Sound_PlayMenu, 1);
                return 1;
            }
        }
        if ((NOW(Input_Pressed) & 0x102) == 0)
            return 0;
        uint8_t step = (uint8_t)NOW(STEP_WORD);
        NOW(STEP_WORD) ^= (uint8_t)((uint8_t)(step - 1) ^ step);
        return 0;
    }
    return 1;
}
