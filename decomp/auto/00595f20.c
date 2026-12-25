#include "../cards.h"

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
