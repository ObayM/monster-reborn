/* Effects on life points, dice, coins, skipped phases */
#include "../../cards.h"
#include "../../types/cursor.h"

/* a healing card's effect: how many life points it gives depends on which card it is */
GAME_FN(0x584d00, CDECLCALL, uint16_t, Run_GainLife, (Effect *effect)) {
    if (effect->negated) return (uint32_t)(uintptr_t)effect & 0xffff0000;

    uint32_t player = effect->targets[0] & 1;
    uint16_t kind = KIND(effect->id);
    uint32_t amount = 0;

    if (kind == KIND_BLUE_MEDICINE) {
        amount = 400;
    } else if (kind >= KIND_MOOYAN_CURRY && kind <= KIND_DIAN_KETO_THE_CURE_MASTER) {
        switch (kind - KIND_MOOYAN_CURRY) {
        case 0: amount = 200; break;
        case 1: amount = 500; break;
        case 2: amount = 600; break;
        case 3: amount = 800; break;
        case 4: amount = 1000; break;
        }
    }
    return CALL(Player_GainLife, player, amount) & 0xffff0000;
}

/* cards that gain their user a thousand life points, one of them both players */
GAME_FN(0x584de0, CDECLCALL, uint16_t, Run_GainThousand, (Effect *effect))
{
    if (effect->negated)
        return 0;

    switch (KIND(effect->id)) {
    case 0x523:
        CALL(Player_GainLife, effect->player, 1000);
        CALL(Player_GainLife, 1 - effect->player, 1000);
        break;
    case 0x5a2:
        CALL(Player_GainLife, effect->player, 1000);
    }
    return 0;
}

/* deals an effect's direct damage, the amount depending on which card it belongs to */
GAME_FN(0x584e60, CDECLCALL, uint16_t, Run_DealDamage, (Effect *effect)) {
    uint32_t opponent = 1 - effect->player;

    if (effect->negated) return 0;

    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_CATAPULT_TURTLE:
        return CALL(Player_TakeDamage, opponent, effect->targets[0]) & 0xffff0000;
    case KIND_BOWGANIAN:
        return CALL(Player_TakeDamage, opponent, CALL(Field_CountSpells, opponent, 0, 0, 1) * 500) & 0xffff0000;
    case KIND_SPARKS:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 200) & 0xffff0000;
    case KIND_HINOTAMA:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 500) & 0xffff0000;
    case KIND_FINAL_FLAME:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 600) & 0xffff0000;
    case KIND_OOKAZI:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 800) & 0xffff0000;
    case KIND_NEEDLE_BALL:
    case KIND_MINAR:
        return CALL(Player_TakeDamage, opponent, 1000) & 0xffff0000;
    case KIND_CANNON_SOLDIER:
        return CALL(Player_TakeDamage, opponent, 500) & 0xffff0000;
    case KIND_RAIMEI:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 300) & 0xffff0000;
    case KIND_JUST_DESSERTS:
        return CALL(Player_TakeDamage, opponent, CALL(Field_CountMonsters, opponent) * 500) & 0xffff0000;
    case KIND_RESTRUCTER_REVOLUTION: {
        uint32_t target = effect->targets[0] & 1;
        return CALL(Player_TakeDamage, target, PLAYERS[target].hand_count * 200) & 0xffff0000;
    }
    case KIND_TYPE_ZERO_MAGIC_CRUSHER: {
        Place *place = PLACE_OF(effect->player, effect->place);
        if (place->card.id == effect->id && effect->targets[0] != 0)
            return CALL(Player_TakeDamage, opponent, 500) & 0xffff0000;
        return CALL(Player_TakeDamage, opponent, 0) & 0xffff0000;
    }
    case KIND_SUPER_CONDUCTOR_TYRANNO:
        return CALL(Player_TakeDamage, opponent, 1200) & 0xffff0000;
    case KIND_LADY_ASSAILANT_OF_FLAMES:
    case KIND_FIRE_SORCERER:
        return CALL(Player_TakeDamage, opponent, 800) & 0xffff0000;
    default:
        return CALL(Player_TakeDamage, opponent, 0) & 0xffff0000;
    }
}

/* Tremendous Fire: 1000 damage to the other player, 500 to the one who played it */
GAME_FN(0x585130, CDECLCALL, uint16_t, Run_TremendousFire, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t player = effect->player;
    CALL(Player_TakeDamage, 1 - player, 1000);
    player = effect->player;   /* read again, the first call may have changed it */
    CALL(Player_TakeDamage, player, 500);
    return 0;
}

/* Flipped up it gives 3000 life points, once it leaves the field it takes 5000 */
GAME_FN(0x585970, CDECLCALL, uint32_t, Run_TheImmortalOfThunder, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    if (effect->part == 2)
        return CALL(Player_LoseLife, effect->player, 5000) & 0xffff0000u;
    return CALL(Player_GainLife, effect->player, 3000) & 0xffff0000u;
}

GAME_FN(0x5897e0, CDECLCALL, uint16_t, Run_ShareThePain, (uint8_t *p)) {
    if ((p[4] & 4) == 0) {
        uint32_t b = (*(volatile uint8_t *)(p + 2)) & 1;
        if (CALL(Field_CountTributes, 1u - b, 0xffffffffu) != 0) {
            uint32_t b2 = (*(volatile uint8_t *)(p + 2)) & 1;
            (void)CALL(Question_Tribute, 1u - b2, 0xffffu, 1u);
        }
    }
    return 0;
}

/* Curse of Fiend: switches every face-down attack position monster on both sides */
GAME_FN(0x589860, CDECLCALL, uint16_t, Run_CurseOfFiend, (Effect *effect)) {
    if (effect->negated)
        return 0;

    for (uint32_t round = 0; round < 2; round++) {
        uint32_t side = round == 0 ? effect->player : 1u - effect->player;

        for (uint32_t slot = 0; slot < 5; slot++) {
            Place *place = PLACE_OF(side, slot);
            if (place->card.id == 0)
                continue;
            if (CALL(Effect_SwitchPosition, effect, side, slot, place->defense && !place->face_up, 1) != 0)
                CALL(Place_ChangeFlag, side, slot, PLACE_FLAG_POSITION_LOCKED, 1);
        }
    }
    return 0;
}

/* Time Seal: the other player skips their next draw phase */
GAME_FN(0x58a140, CDECLCALL, uint32_t, Run_TimeSeal, (Effect *effect)) {
    uint32_t result = (uint32_t)effect;

    if (!effect->negated)
        result = CALL(Player_ChangeFlag, 1 - effect->player, PLAYER_FLAG_SKIP_DRAW, 1);

    return result & 0xffff0000u;
}

/* Gift of the Mystical Elf: gain 300 life points for every monster on the field */
GAME_FN(0x58a200, CDECLCALL, uint16_t, Run_GiftOfTheMysticalElf, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t count = CALL(Field_CountMonsters, 1u);
    count += CALL(Field_CountMonsters, 0u);

    if ((int32_t)count > 0)
        CALL(Player_GainLife, effect->player, count * 300u);

    return 0;
}

/* Solomon's Lawbook keeps a flag on its owner's player set for as long as it counts;
 * a negated effect leaves everything alone. */
GAME_FN(0x58a660, CDECLCALL, uint32_t, Run_SolomonsLawbook, (Effect *effect))
{
    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    return CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_SKIP_STANDBY, 1) & 0xffff0000u;
}

/* Ceasefire: its two steps, turning the face-down monsters over and then 500 damage per face-up effect monster */
GAME_FN(0x58bf40, CDECLCALL, uint16_t, Run_Ceasefire, (Effect *effect))
{
    if (effect->negated)
        return 0;

    switch (Ask_RunStep) {
    case KIND_KING_OF_THE_BEASTS: {
        uint32_t count = 0;
        for (uint32_t player = 0; player < 2; player++) {
            for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
                Place *spot = PLACE_OF(player, place);
                if (spot->card.id != 0 && spot->face_up && CALL(Card_IsEffectMonster, spot->card.id))
                    count++;
            }
        }
        if (count > 0)
            CALL(Player_TakeDamage, 1 - effect->player, count * 500);
        return 0;
    }
    case KIND_ASSAULT_MERCENARY:
        for (uint32_t round = 0; round < 2; round++) {
            uint32_t player = round == 0 ? 1 - effect->player : effect->player;
            for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
                Place *spot = PLACE_OF(player, place);
                if (spot->card.id != 0 && !spot->face_up && spot->defense)
                    CALL(Place_TurnOverBy, effect, player, place, 0);
            }
        }
        return KIND_KING_OF_THE_BEASTS;
    default:
        return 0;
    }
}

/* Graceful Dice and Skull Dice */
GAME_FN(0x58ca70, CDECLCALL, uint32_t, Run_RollDice, (Effect *effect))
{
    uint32_t roll = (uint32_t)CALL(Rand_Range, 6) + 1;
    if (effect->negated) return roll & 0xffff0000u;

    uint32_t kind = KIND((roll & 0xffff0000u) | effect->id);
    uint32_t target, number, extra;
    if (kind == KIND_GRACEFUL_DICE) {
        target = effect->player;
        number = 0xe2;
        extra = 0;
    } else if (kind == KIND_SKULL_DICE) {
        target = 1 - effect->player;
        number = 0xe3;
        extra = 0;
    } else {
        target = (uint32_t)(uintptr_t)effect;
        number = target;
        extra = kind - KIND_SKULL_DICE;
    }

    CALL(Event_Post, ((extra & 0xffff0000u) | effect->from) << 15 | number, roll, effect->place, 0);

    uint32_t result = target & 1;
    for (uint32_t place = 0; place < 5; place++) {
        Place *there = PLACE_OF(target, place);
        if (!there->face_up || !there->card.id) continue;
        result = CALL(Place_AddLinkFrom, effect->player, effect->id, (place & 0xff) << 8 | (target & 0xff),
                      (roll & 0xff) << 8 | LINK_STATS_MARK);
    }
    return result & 0xffff0000u;
}

/* Sebek's Blessing: its holder gains life points equal to the attack's damage */
GAME_FN(0x58d930, CDECLCALL, uint16_t, Run_SebeksBlessing, (Effect *effect)) {
    uint32_t value = effect->value;

    if (!effect->negated)
        value = CALL(Player_GainLife, effect->player, value & 0xffff);

    return value & 0xffff0000u;
}

/* The coin toss of the effect: if the guess was right the player draws up to five cards, otherwise he gets a mark. */
GAME_FN(0x58ed20, CDECLCALL, uint16_t, Run_Gamble, (Effect *effect))
{
    if (effect->negated) return 0;

    uint32_t step = Ask_RunStep;
    if (step == 0x7f) {
        uint32_t roll = CALL(Rand_Range, 2);
        CALL(Event_Post, ((roll & 0xffff0000u) | effect->from) << 15 | EVENT_TOSS_COIN,
             Dialog_Answer, roll, effect->place);

        if (roll == Dialog_Answer) {
            uint32_t player = effect->player;
            uint32_t count = PLAYER_OF(player)->hand_count;
            if (count < 5) CALL(Player_Draw, player, 5 - count);
        } else {
            CALL(Player_AddMark, effect->player, effect->id, 0x23);
        }
        return 0xa;
    }
    if (step != 0x80) return 0;

    if (IS_COMPUTER(effect->player)) {
        Dialog_Answer = (uint16_t)CALL(Rand_Range, 2);
        return 0x7f;
    }
    CALL(Dialog_SetText, 0x38);     /* "Coin-toss Selection:" */
    CALL(Dialog_SetKind, DIALOG_COIN, 0);
    return 0x7f;
}

/* Destroys the field card of the effect's player when it is the card the effect names. */
GAME_FN(0x58ee30, CDECLCALL, uint32_t, Run_BurningLand, (Effect *effect))
{
    if (effect->negated) return 0;
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    return CALL(Field_DestroyBy, effect, 0x04000400u) & 0xffff0000u;
}

/* Magic Crusher: with a target set and its card still in place, the other player takes 500 damage */
GAME_FN(0x58f5d0, CDECLCALL, uint32_t, Run_TypeZeroMagicCrusher, (Effect *effect)) {
    if (effect->negated) return 0;

    Place *place = PLACE_OF(effect->player, effect->place);
    if (place->card.id != effect->id || effect->targets[0] == 0) return 0;

    uint32_t result = CALL(Player_TakeDamage, 1 - effect->player, 500);
    return result & 0xffff0000u;
}

/* Destiny Board: lays down its next letter. A letter taken from the hand that Graverobber had stolen costs 2000 */
GAME_FN(0x590d80, CDECLCALL, uint32_t, Run_DestinyBoard, (Effect *effect)) {
    uint16_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;

    uint32_t zone = CALL(Field_FindFreeSpellZone, player);
    Place *board = PLACE_OF(player, place);
    uint32_t letters = board->turns;

    if (effect->negated)
        return 0;
    if (board->card.id != effect->id)
        return 0;

    if ((from & 0x3000) == 0)   /* part 0 */
        return CALL(Event_Post, (uint32_t)from << 15 | EVENT_SHOW_DESTINY_LETTER, 0, place, 0) & 0xffff0000;
    if (letters > 3)
        return 0;

    uint32_t wanted = KIND_SPIRIT_MESSAGE_I + letters;

    if (CALL(Deck_CountKind, player, wanted) != 0) {
        CALL(Event_Post, EVENT_OF(player, EVENT_COUNT_TURNS), place, 1, 0);
        CALL(Deck_SummonKind, player, wanted, zone);
        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_DESTINY_LETTER), letters + 1, zone, 0);
        return CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_DECK), 0, 0, 0) & 0xffff0000;
    }

    uint8_t hand_count = PLAYER_OF(player)->hand_count;
    if (hand_count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint32_t kind = CALL(Card_Kind, PLAYER_OF(player)->hand[i].id);
        if ((kind & 0xffff) == wanted)
            break;
        i++;
        if (hand_count <= i)
            return kind & 0xffff0000;
    }

    CALL(Event_Post, EVENT_OF(player, EVENT_COUNT_TURNS), place, 1, 0);
    uint32_t serial = Card_Serial(PLAYER_OF(player)->hand[i].word);
    CALL(Event_PutOnField, player, PLACE_HAND, serial, player, zone, 1, 0);
    CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_DESTINY_LETTER), letters + 1, zone, 0);

    if (CALL(Player_FindStolenCard, player, Card_Serial(PLAYER_OF(player)->hand[i].word)) == 0)
        return 0;
    uint32_t graverobber = CALL(Card_FromKind, KIND_GRAVEROBBER);
    CALL(Event_ShowCard, player, graverobber);
    return CALL(Player_TakeDamage, player, 2000) & 0xffff0000;
}
