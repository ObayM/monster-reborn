/* Asking for the targets of later cards */
#include "../../cards.h"
#include "../../types/chain.h"
#include "../../types/cursor.h"

/* Prohibition: the computer forbids a random card of its hand, the player picks a card type and then a card */
GAME_FN(0x595f20, CDECLCALL, uint32_t, Ask_Prohibition, (Effect *effect))
{
    switch (ASKED) {
    case 0:
        if (IS_COMPUTER(effect->player)) {
            Player *opponent = PLAYER_OF(1 - effect->player);
            uint32_t count = opponent->hand_count;
            ANSWER = count ? opponent->hand[CALL(Rand_Range, count)].id : CALL(Card_FromKind, KIND_MONSTER_REBORN);
            ASK_STEP(5);    /* on to opening the list */
            return 0;
        }
        effect->flags &= 0x1fff;    /* forget the card picked before */
        SHOW(0x91);
        break;
    case 1:
        SHOW(0x104);
        YES_OR_NO(3, -1);
        break;
    case 2:
        if (!ANSWER) {      /* monster cards: ask which sort */
            SHOW(0x105);
            YES_OR_NO(3, -1);
            break;
        }
        if (ANSWER == 1)
            effect->targets[0] = KIND_GRIFFORE;
        if (ANSWER == 2)
            effect->targets[0] = KIND_TORIKE;
        ASK_STEP(ASKED + 2);
        return 0;
    case 3:
        if (ANSWER == 0)
            effect->targets[0] = KIND_KARBONALA_WARRIOR;
        if (ANSWER == 1)
            effect->targets[0] = KIND_ROGUE_DOLL;
        if (ANSWER == 2)
            effect->targets[0] = KIND_OSCILLO_HERO_2;
        break;
    case 4:
        CALL(Selection_Open, effect->player, effect->targets[0], KIND(effect->id), 0);
        break;
    case 5:
        effect->flags &= 0x1fff;
        CALL(Effect_PushTarget, effect, ANSWER);
        CALL(Event_AddLink, effect->player, effect->targets[0], TABLE_SPOT(effect->player, effect->place),
             LINK_PROHIBITED);
        break;
    case 6:
        CALL(Question_YesNoAbout, 1 - effect->player, KIND_PROHIBITION, ANSWER);
        return 1;
    default:
        return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}

GAME_FN(0x5961c0, CDECLCALL, uint32_t, Ask_Riryoku, (uint8_t *card)) {
#define TARGET_STEP GAME_VAR(uint16_t, ADDR(Ask_TargetStep))
#define SET_STEP(to) (TARGET_STEP ^= ((to) ^ TARGET_STEP) & 0xff)
    uint32_t player, place;
    switch (Ask_TargetStep) {
    case 0: {
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (CALL(CanUse_Riryoku, card, 0, 0) == 0) return 1;
        uint32_t me = FIELD(uint16_t, card, 2) & 1;
        if (Duel_Seats >> 1 & 3 & 1 << me) {
            uint32_t picked = 0;
            player = me ^ 1;
            for (int side = 0; side < 2; side++, player ^= 1)
                for (place = 0; (int)place <= 4; place++) {
                    if (CALL(Effect_IsTarget, card, player, place) == 0) continue;
                    CALL(Effect_AddTarget, card, player, place);
                    if (++picked >= 2) return 1;
                }
            return 1;
        }
        CALL(Dialog_SetText, 0x92);
        SET_STEP(TARGET_STEP + 1);
        return 0;
    }
    case 1:
        if (Input_Pressed & 0x102) {
            SET_STEP(TARGET_STEP - 1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0;
        player = Cursor_Player;
        place = Cursor_Index + Cursor_Place;
        if (CALL(Effect_IsTarget, card, player, place) != 0 && CALL(Ask_ConfirmTarget, card, player, place) != 0) SET_STEP(TARGET_STEP + 1);
        return 0;
    case 2:
        CALL(Dialog_SetText, 0x93);
        SET_STEP(TARGET_STEP + 1);
        return 0;
    case 3:
        if (Input_Pressed & 0x102) {
            SET_STEP(TARGET_STEP - 1);
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0;
        player = Cursor_Player;
        place = Cursor_Index + Cursor_Place;
        if (CALL(Effect_GetTarget, card, 0) == ((place & 0xff) << 8 | (player & 0xff))) return 0;
        if (CALL(Effect_IsTarget, card, player, place) == 0) return 0;
        return CALL(Ask_ConfirmTarget, card, player, place) != 0;
    }
    return 1;
}

/* the computer's pick, or the first valid target if it has none */
static uint32_t choose_target(Effect *effect, uint32_t of_opponent, int32_t picked)
{
    if (picked < 0) {
        for (picked = 0; picked < 5; picked++) {
            if (CALL(Effect_IsTarget, effect, of_opponent ? 1 - OWNER(effect) : OWNER(effect), picked))
                break;
        }
    }
    return picked;
}

GAME_FN(0x5963e0, CDECLCALL, uint32_t, Ask_MysticBox, (Effect *effect, uint32_t link))
{
    switch (ASKED) {
    case 0:
        effect->target_count = 0;
        if (!CALL(CanUse_MysticBox, effect, link, 0)) return 1;
        if (!COMPUTER(OWNER(effect))) {
            SHOW(0x94);
            break;
        }
        {
            uint32_t picked = choose_target(effect, 1, CALL(Cpu_PickTarget, effect, 1 - OWNER(effect), 1, 1, -1));
            CALL(Effect_AddTarget, effect, 1 - OWNER(effect), picked);
            picked = choose_target(effect, 0, CALL(Cpu_PickTarget, effect, OWNER(effect), -1, -1, -1));
            CALL(Effect_AddTarget, effect, OWNER(effect), picked);
        }
        return 1;
    case 1:
    case 3: {
        if (CANCELLED) {
            ASK_STEP(ASKED - 1);
            return 0;
        }
        uint32_t allowed = ASKED == 1 ? 0xf00000 : 0xf0;
        CALL(Hint_WrongTarget);
        if (!CALL(Pick_ClickedOn, allowed)) return 0;
        uint32_t picked = Cursor_Place + Cursor_Index;
        uint32_t player = Cursor_Player;
        if (!CALL(Effect_IsTarget, effect, player, picked) || !CALL(Ask_ConfirmTarget, effect, player, picked))
            return 0;
        break;
    }
    case 2:
        SHOW(0x95);
        break;
    default:
        return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}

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
        if ((NOW(Trigger_State) & 0x7f00) != 0) {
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
            } while (i < (int32_t)((NOW(Trigger_State) >> 8) & 0x7f));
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

GAME_FN(0x596910, CDECLCALL, int, Ask_NewAttackTarget, (Effect *effect))
{
    switch (ASKED) {
    case 0:
        effect->flags &= 0x1fff;
        if (!CALL(Effect_CountTargets, effect)) return -1;
        if (COMPUTER(OWNER(effect))) {
            int target_player = (KIND(EFFECT_ID(effect)) == KIND_ANCIENT_LAMP) ^ OWNER(effect);
            int place = CALL(Cpu_PickBestMonster, OWNER(effect), target_player, -1, 1, 0);
            if (place < 0 || !CALL(Effect_IsTarget, effect, target_player, place))
                place = CALL(Cpu_PickBestMonster, OWNER(effect), target_player, place, 1, 0);
            if (place >= 0 && CALL(Effect_IsTarget, effect, target_player, place)) {
                CALL(Effect_AddTarget, effect, target_player, place);
                return 1;
            }
        }
        switch (KIND(EFFECT_ID(effect))) {
        case KIND_ANCIENT_LAMP:
            if (COMPUTER(OWNER(effect)))
                ANSWER = 1;
            else {
                SHOW_NAME(0x100, 0xe2, EFFECT_ID(effect));
                YES_OR_NO(1, 0);
            }
            break;
        case KIND_SHIFT:
        case KIND_MAGICIANS_VALKYRIA:
            if (!COMPUTER(OWNER(effect))) SHOW(0xf);
            ANSWER = 1;
            break;
        }
        ASK_STEP(ASKED + 1);
        return 0;
    case 1:
        if (!ANSWER) return -1;
        int player;
        int place;
        if (COMPUTER(OWNER(effect))) {
            player = CALL(Rand_Range, 2);
            place = CALL(Rand_Range, 5);
        } else {
            CALL(Hint_WrongTarget);
            if (CANCELLED) {
                ASK_STEP(ASKED - 1);
                return 0;
            }
            if (!CALL(Cursor_IsOnCard)) return 0;
            player = CURSOR.now.player;
            place = CURSOR.now.index;
        }
        return CALL(Effect_IsTarget, effect, player, place) && CALL(Ask_ConfirmTarget, effect, player, place);
    }
    return 1;
}

GAME_FN(0x596ba0, CDECLCALL, uint32_t, Ask_DesGardius, (Effect *effect, uint32_t arg))
{
    effect->part = 1;
    uint32_t result = CALL(Ask_EquipTarget, effect, arg);
    effect->part = 2;
    return result;
}

static uint32_t InsectImitation_Finish(Effect *effect, uint32_t player, uint32_t place)
{
    uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
    uint16_t *base = &GAME_VAR(uint16_t, ADDR(Place_Card));
    uint16_t raw = *(uint16_t *)((uint8_t *)base + offset);
    uint32_t value = ((uint32_t)raw) & 0xfffu;
    uint32_t result = CALL(Card_Level, value);
    result = result + 1u;
    CALL(Effect_PushTarget, effect, result);
    return 1;
}

GAME_FN(0x596be0, CDECLCALL, uint32_t, Ask_InsectImitation, (Effect *effect))
{
    uint8_t state = Ask_TargetStep;

    if (state == 0) {
        uint32_t bits;
        uint32_t shift;
        uint32_t outer;

        effect->flags &= 0x1fff;

        bits = ((uint32_t)Duel_Seats >> 1) & 3u;
        shift = (uint32_t)(FIELD(uint8_t, effect, 2) & 1u);

        if (((bits >> shift) & 1u) != 0) {
            for (outer = 0; outer < 2u; ++outer) {
                uint32_t player = ((uint32_t)(FIELD(uint8_t, effect, 2) & 1u)) ^ ((outer == 0u) ? 1u : 0u);
                uint32_t place;

                for (place = 0; place < 5u; ++place) {
                    if (CALL(Effect_IsTarget, effect, player, place) != 0) {
                        CALL(Place_Tribute, player, place);
                        return InsectImitation_Finish(effect, player, place);
                    }
                }
            }
            return 1;
        }

        CALL(Dialog_SetText, 0x9au);

        {
            uint8_t al = Ask_TargetStep;
            uint8_t dl = (uint8_t)(al + 1u);
            dl = (uint8_t)(dl ^ al);
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)dl;
        }
        return 0;
    }

    if (state == 1) {
        if ((Input_Pressed & 0x102u) != 0) {
            uint8_t dl = (uint8_t)(state - 1u);
            dl = (uint8_t)(dl ^ state);
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)dl;
            return 0;
        }

        CALL(Hint_WrongTarget);

        if (CALL(Pick_ClickedOn, 0x00f000f0u) == 0) {
            return 0;
        }

        {
            uint32_t cursor_place = Cursor_Place;
            uint32_t cursor_index = Cursor_Index;
            uint32_t cursor_player = Cursor_Player;
            uint32_t place = cursor_place + cursor_index;

            if (CALL(Effect_IsTarget, effect, cursor_player, place) == 0) {
                return 0;
            }
            if (CALL(Pick_IsConfirmed) == 0) {
                return 0;
            }

            CALL(Place_Tribute, cursor_player, place);
            return InsectImitation_Finish(effect, cursor_player, place);
        }
    }

    return 0;
}

/* Ground Collapse: two monster zones are shut, picked by the player or searched out for the computer. */
GAME_FN(0x596d70, CDECLCALL, uint32_t, Ask_GroundCollapse, (Effect *effect)) {
    uint8_t text[256];
    uint32_t step = Ask_TargetStep;

    switch (step) {
    case 0: {
        FIELD(uint16_t, effect, 4) &= 0x1fff;
        uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        if (((((seats >> 1) & 3u) >> player) & 1u) == 0u) {
            CALL(Format_PercentD, text, 0x9Bu, 2u);
            CALL(Dialog_SetText, text);
            uint8_t next = Ask_TargetStep;
            Ask_TargetStep = (uint8_t)(next + 1u);
            return 0;
        }

        int32_t found = 0;
        int32_t round = 0;
        do {
            int32_t zone = 0;
            uint32_t side = (FIELD(uint8_t, effect, 2) & 1u) ^ (round == 0 ? 1u : 0u);
            do {
                uint32_t spot = CALL(Zone_IsFree, side, (uint32_t)zone);
                if (spot != 0u) {
                    uint32_t number = (((uint32_t)FIELD(uint16_t, effect, 2) << 15) & 0xffffu) | 8u;
                    uint32_t shifted = ((uint32_t)(uint8_t)zone) << 8;
                    CALL(Event_Post, (spot & 0xffff0000u) | number, side, shifted, 1u);
                    CALL(Effect_PushTarget, effect, shifted | side);
                    found = found + 1;
                    if (found > 1) {
                        return 1;
                    }
                }
                zone = zone + 1;
            } while (zone < 5);
            round = round + 1;
        } while (round < 2);
        return 1;
    }

    case 1: {
        if ((Input_Pressed & 0x102u) != 0u) {
            uint8_t next = Ask_TargetStep;
            Ask_TargetStep = (uint8_t)(next - 1u);
            return 0;
        }

        CALL(Hint_WrongTarget);
        uint32_t side = Cursor_Player;
        uint32_t picked = Cursor_Place + Cursor_Index;
        int32_t zone = (int32_t)picked;
        if (4 < zone) {
            return 0;
        }
        uint32_t spot = CALL(Zone_IsFree, side, (uint32_t)zone);
        if (spot == 0u) {
            return 0;
        }

        CALL(FieldView_MarkZone, side, (uint32_t)zone);
        if ((Input_Pressed & 0x201u) == 0u) {
            return 0;
        }

        uint32_t number = (((uint32_t)FIELD(uint16_t, effect, 2) << 15) & 0xffffu) | 8u;
        uint32_t first = (Input_Pressed & 0xffff0000u) | number;
        uint32_t shifted = ((uint32_t)(uint8_t)zone) << 8;
        CALL(Event_Post, first, side, shifted, 1u);
        uint32_t target = shifted | (side & 0xffu);
        CALL(Effect_PushTarget, effect, target);

        uint8_t next = Ask_TargetStep;
        Ask_TargetStep = (uint8_t)(next + 1u);
        return 0;
    }

    case 2: {
        uint8_t next = Ask_TargetStep;
        Ask_TargetStep = (uint8_t)(next + 1u);
        return 0;
    }

    case 3: {
        if ((Input_Pressed & 0x102u) != 0u) {
            return 0;
        }

        CALL(Hint_WrongTarget);
        uint32_t side = Cursor_Player;
        uint32_t picked = Cursor_Place + Cursor_Index;
        int32_t zone = (int32_t)picked;
        if (4 < zone) {
            return 0;
        }
        uint32_t spot = CALL(Zone_IsFree, side, (uint32_t)zone);
        if (spot == 0u) {
            return 0;
        }

        uint32_t shifted = ((uint32_t)(uint8_t)zone) << 8;
        uint32_t target = shifted | (side & 0xffu);
        if ((uint16_t)target == FIELD(uint16_t, effect, 6)) {
            return 0;
        }

        CALL(FieldView_MarkZone, side, (uint32_t)zone);
        if ((Input_Pressed & 0x201u) == 0u) {
            return 0;
        }

        uint32_t number = (((uint32_t)FIELD(uint16_t, effect, 2) << 15) & 0xffffu) | 8u;
        CALL(Event_Post, number, side, shifted, 1u);
        CALL(Effect_PushTarget, effect, target);

        uint8_t next = Ask_TargetStep;
        Ask_TargetStep = (uint8_t)(next + 1u);
        return 0;
    }

    default:
        return 1;
    }
}

GAME_FN(0x597030, CDECLCALL, int, Ask_BrainCrusher, (Effect *effect)) {
    if (ASKED == 1) return ANSWER ? 1 : -1;
    if (ASKED) return 1;
    uint32_t player = OWNER(effect);
    effect->target_count = 0;
    int k = CALL(Player_FindMark, player, KIND_BRAIN_CRUSHER);
    if (k < 0) return -1;
    uint32_t which = GAME_VAR(uint8_t, ADDR(Player_MarkValue) + OWNER(effect) * SIDE + k * 2);
    uint32_t at = CALL(Card_FindLocation, which);
    uint32_t id = *(uint32_t *)CALL(Card_At, at & 0xff, at >> 8 & 0xff, at >> 16) & 0xfff;
    CALL(Effect_PushTarget, effect, which);
    CALL(Player_DropMark, OWNER(effect), KIND(EFFECT_ID(effect)), 0);
    if (COMPUTER(OWNER(effect))) ANSWER = 1;
    else {
        SHOW_NAME(0x100, 0xd, id);
        YES_OR_NO(1, 0);
    }
    ASK_STEP(ASKED + 1);
    return 0;
}

GAME_FN(0x5971a0, CDECLCALL, uint32_t, Ask_ScrollOfBewitchment, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t state = (uint32_t)Ask_TargetStep;
    if (state <= 1) {
        if (CALL(Ask_EquipTarget, (uint32_t)param_1, param_2) == 0)
            return 0;
    } else if (state == 2) {
        uint32_t r = CALL(Effect_GetTarget, (uint32_t)param_1, 0);
        uint32_t sel = CALL(Monster_Attribute, r & 0xff, (r >> 8) & 0xff);
        uint32_t sh = (((sel & 0xff) - 1u) & 31u);
        uint32_t mask = (1u << sh) ^ 0xffu;
        uint32_t bit = (uint32_t)(param_1[2] & 1);
        CALL(Question_Attribute, bit, 1, mask);
    } else {
        uint32_t v = (uint32_t)Question_Result;
        uint32_t idx = 1;
        if ((v & 1) == 0) {
            uint32_t ecx = 0;
            do {
                idx++;
                ecx++;
            } while ((v & (1u << (ecx & 31))) == 0);
        }
        CALL(Effect_PushTarget, (uint32_t)param_1, idx);
        return 1;
    }
    {
        uint8_t al = Ask_TargetStep;
        uint8_t cl = (uint8_t)((uint8_t)(al + 1) ^ al);
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)cl;
    }
    return 0;
}

GAME_FN(0x597270, CDECLCALL, uint32_t, Ask_TornadoBird, (uint16_t *card, uint32_t param_2)) {
    int32_t outer, inner;
    uint32_t done, sel, r, u, sum, v, expected;

    if (((((Duel_Seats >> 1) & 3) >> (FIELD(uint8_t, card, 2) & 1)) & 1) != 0) {
        done = 0;
        FIELD(uint16_t, card, 4) &= 0x1fff;
        for (outer = 0; outer < 2; outer++) {
            if (outer == 0)
                sel = 1 - (FIELD(uint8_t, card, 2) & 1);
            else
                sel = FIELD(uint8_t, card, 2) & 1;
            for (inner = 5; inner <= 10; inner++) {
                if (CALL(Effect_IsTarget, card, sel, (uint32_t)inner) != 0) {
                    CALL(Ask_ConfirmTarget, card, sel, (uint32_t)inner);
                    done++;
                    if (done == 2)
                        return 1;
                }
            }
        }
        return 1;
    }

    switch (Ask_TargetStep) {
    case 0: {
        uint8_t buf[256];
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (CALL(CanUse_TornadoBird, card, param_2, 0) == 0)
            return 1;
        CALL(Format_PercentD, buf, 0xa1, 2);
        CALL(Dialog_SetText, buf);
        Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1);
        return 0;
    }
    case 1:
        if ((Input_Pressed & 0x102) == 0) {
            CALL(Hint_WrongTarget);
            r = CALL(Pick_ClickedOn, 0xe000e);
            u = Cursor_Player;
            if (r == 0)
                return 0;
            sum = Cursor_Index + Cursor_Place;
            if (CALL(Effect_IsTarget, card, Cursor_Player, sum) == 0)
                return 0;
            if (CALL(Ask_ConfirmTarget, card, u, sum) == 0)
                return 0;
            Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1);
        } else {
            Ask_TargetStep = (uint8_t)(Ask_TargetStep - 1);
        }
        return 0;
    case 2:
        Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1);
        return 0;
    case 3:
        if ((Input_Pressed & 0x102) == 0) {
            CALL(Hint_WrongTarget);
            r = CALL(Pick_ClickedOn, 0xe000e);
            u = Cursor_Player;
            if (r != 0) {
                sum = Cursor_Index + Cursor_Place;
                v = CALL(Effect_GetTarget, card, 0);
                expected = ((sum & 0xff) << 8) | (u & 0xff);
                if (v != expected) {
                    if (CALL(Effect_IsTarget, card, u, sum) != 0) {
                        if (CALL(Ask_ConfirmTarget, card, u, sum) != 0)
                            return 1;
                    }
                }
            }
        }
        return 0;
    }
    return 0;
}

/* the computer takes a random one of its own */
GAME_FN(0x5974d0, CDECLCALL, uint32_t, Ask_OwnTarget, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x430);
    return CALL(Ask_PickTarget, effect, cause);
}

GAME_FN(0x597520, CDECLCALL, uint32_t, Ask_DarkSpiritOfTheSilent, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x5f9);
    return CALL(Ask_PickTarget, effect, cause);
}

GAME_FN(0x597570, CDECLCALL, uint32_t, Ask_SpellOrTrap, (Effect *effect, Effect *cause)) {
    if (IS_COMPUTER(effect->player))
        return CALL(Cpu_AskTarget, effect, cause, 0x1d4);
    return CALL(Ask_PickTarget, effect, cause);
}
