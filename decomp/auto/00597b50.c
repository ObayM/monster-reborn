#include "../types/chain.h"

/* the text of what just happened */
GAME_FN(0x597b50, CDECLCALL, uint32_t, Chain_DescribeTrigger, (uint8_t *text))
{
    uint8_t buf[256];
    uint32_t state;
    uint32_t slot;
    uint32_t kind;
    uint32_t info;
    uint32_t battle;
    uint32_t base;
    uint32_t fight;
    uint32_t defender;
    uint32_t target_place;
    uint32_t offset;
    uint32_t card_id;
    uint32_t name;
    uint32_t how;
    int code;

    *text = 0;
    state = Trigger_State;
    if ((state & 0x7f00) == 0)
        goto done;

    slot = (state >> 8) & 0x7f;
    kind = *(const uint8_t *)(ADDR(Trigger_Count) + slot);
    info = *(const uint32_t *)(ADDR(Trigger_Values) + slot * 4);

    if (kind - 1 > 0x1d)
        goto br;

    code = 0;
    switch (kind) {
    case TRIGGER_DRAW_PHASE_OVER:
        code = 0x102;
        break;
    case TRIGGER_END_PHASE:
        code = 0xfb;
        break;
    case TRIGGER_NORMAL_SUMMON:
    case TRIGGER_FLIP_SUMMON:
    case TRIGGER_SPECIAL_SUMMON:
    case TRIGGER_SET_OR_TURNED:
        if (kind == TRIGGER_NORMAL_SUMMON) base = 0xfc;
        else if (kind == TRIGGER_FLIP_SUMMON) base = 0xfe;
        else if (kind == TRIGGER_SPECIAL_SUMMON) base = 0x100;
        else base = 0xaf;
        code = (int)(base + (((info >> 8) & 1) ^ (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)));
        break;
    case 0xa:
        code = 0xb2;
        break;
    case 0xb:
        code = 0xb3;
        break;
    case 0xc:
        code = 0xb4;
        break;
    case TRIGGER_BATTLE_CALCULATED:
        battle = Battle_State;
        if ((battle & 0x3800) < 0x2001) {
            CALL(Format_PercentD, buf, 0x10a, info & 0xffff);
            CALL(Format_PercentD, text, buf, info >> 16);
        }
        goto br;
    case TRIGGER_BATTLE_DAMAGE:
        code = (int)(0xba - ((((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1) != ((info >> 24) & 0xf)) ? 1 : 0));
        break;
    case TRIGGER_EFFECT_DAMAGE:
        code = (int)(0xbd + ((((info >> 16) & 0xff) == ((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1)) ? 1 : 0));
        break;
    case TRIGGER_ATTACK:
        code = (int)(0xb6 + ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1) ^ (Battle_State & 1)));
        break;
    case TRIGGER_TARGET_FLIPPED:
        battle = Battle_State;
        if ((battle & 0x3800) < 0x2001) {
            fight = battle & 0xffff;
            defender = (fight >> 1) & 1;
            target_place = (fight >> 11) & 7;
            offset = defender * 0xd44 + target_place * 0x90;
            card_id = *(const uint16_t *)(ADDR(Place_Card) + offset) & 0xfff;
            if (card_id != 0 && (*(const uint8_t *)(ADDR(Place_Flags) + offset) & 2) != 0) {
                name = CALL(Card_Name, card_id);
                CALL(Format_ExpandString, text, 0xb1, name);
            }
        }
        goto br;
    case TRIGGER_DESTROYED_IN_BATTLE:
        code = 0xb8;
        break;
    case TRIGGER_BATTLE_ENDS:
        code = 0x110;
        break;
    case 0x17:
        code = 0xc1;
        break;
    case 0x18:
        code = 0xc2;
        break;
    case 0x19:
        code = 0xc3;
        break;
    case TRIGGER_LINKED:
        code = 0xc4;
        break;
    case TRIGGER_DRAWN:
        code = (int)(0xc5 + (((info & 0xff) == ((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1)) ? 1 : 0));
        break;
    case TRIGGER_LEFT_TABLE:
        if ((info & 0x4000) != 0) {
            code = 0x10b;
        } else {
            how = (info >> 18) & 0xf;
            if (how == 0xb)
                code = 0xc7;
            else if (how == 0xe)
                code = 0x10c;
            else
                goto br;
        }
        break;
    case TRIGGER_DECK_TO_GRAVE:
        code = 0xc8;
        break;
    case TRIGGER_DISCARDED:
        code = (int)(0xc9 + (((info & 0xff) == ((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1)) ? 1 : 0));
        break;
    default:
        goto br;
    }

    CALL(Text_Copy, text, code);
br:
    CALL(Text_Append, text, (const char *)STR(0x5eb5d8, "<BR>"));
done:
    return CALL(Text_Append, text, 0x10d);
}
