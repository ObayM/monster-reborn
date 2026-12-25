/* Summoning from the menu, asking for tributes */
#include "../types/cursor.h"

/* how many monsters from the graveyard this one takes to be summoned */
GAME_FN(0x59def0, CDECLCALL, uint32_t, Card_GraveSummonCost, (uint32_t card))
{
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;

    switch (kind) {
    case KIND_DARK_NECROFEAR:
        return 3;
    case KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
        return 2;
    case KIND_BLASTER_DRAGON_RULER_OF_INFERNOS:
    case KIND_TIDAL_DRAGON_RULER_OF_WATERFALLS:
    case KIND_REDOX_DRAGON_RULER_OF_BOULDERS:
    case KIND_TEMPEST_DRAGON_RULER_OF_STORMS:
        return 1;
    default:
        return 0;
    }
}

#define MENU_PLAYER ((uint32_t)DUEL.menu.player)

/* the menu word holds the menu's step in the low byte and the step of the action in the high one */
static void Menu_NextDoStep(void)
{
    uint32_t cursor = GAME_VAR(uint32_t, ADDR(Menu_Cursor));
    uint32_t step = DUEL.menu.step;
    Menu_Cursor = (uint16_t)(((cursor & 0xff00) + 0x100) ^ step);
}

static void Menu_SetDoStep(uint32_t do_step)
{
    uint32_t step = DUEL.menu.step;
    Menu_Cursor = (uint16_t)(step | (do_step << 8));
}

static void Menu_PrevDoStep(void)
{
    uint32_t step = (uint8_t)~DUEL.menu.step;
    uint32_t cursor = GAME_VAR(uint32_t, ADDR(Menu_Cursor));
    Menu_Cursor = (uint16_t)(step ^ ((cursor & 0xff00) - 1));
}

static uint32_t Menu_ByComputer(void)
{
    uint32_t computers = (Duel_Seats >> 1) & 3;
    return (computers >> DUEL.menu.player) & 1;
}

/* tribute nr of Summon_Target is the monster in this zone */
static inline void Summon_SetTribute(uint32_t nr, uint32_t player, uint32_t zone)
{
    uint32_t bits = (zone & 7) << (16 + 3 * nr) | (player & 1) << (28 + nr) | 1u << (25 + nr);
    Summon_Target = bits | (Summon_Target & ~(7u << (16 + 3 * nr) | 1u << (28 + nr)));
}

/* how far doing the action is */
enum summon_menu_step {
    STEP_START = 0,
    STEP_TWO_TRIBUTES = 1,
    STEP_ONE_TRIBUTE = 10,
    STEP_SUMMON = 0xf,
    STEP_MOTH = 0x14,
    STEP_KNIGHT_OF_DESTINY = 0x1e,
    STEP_VALKYRION = 0x28,
    STEP_BANISH_COST = 0x32,
    STEP_BANISH_CHECK = 0x35,
    STEP_BANISH_FIELD = 0x37,
    STEP_DES_GARDIUS = 0x50,
    STEP_SWIFT_GAIA = 0x5a,
};

#define MONSTERS (PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE)
#define BOTH_MONSTERS (MONSTERS << 16 | MONSTERS)

/* asks for the tributes a hand card needs and summons it */
GAME_FN(0x59df40, CDECLCALL, uint32_t, Menu_StepSummon, (uint32_t in_attack, uint32_t itself, uint32_t uses_summon)) {
    char part[256];
    char text[256];
    uint8_t probe[24];   /* a made up Effect */
    uint32_t kind, level, player, result, pick, target, action, cost, wanted, later;
    uint32_t side, index, base_slot, owner, slot, place, owner_bit, must_free, zone, count;
    int32_t i, pass;

    switch (DUEL.menu.do_step) {
    case STEP_START:
        target = Summon_Target;
        DUEL.menu.picks = 0;
        Summon_Target = target & 0xf1ffffff;    /* no tributes yet */
        kind = CALL(Card_Kind, (uint32_t)DUEL.menu.card) & 0xffff;
        if (kind > KIND_SWIFT_GAIA_THE_FIERCE_KNIGHT) {
            if (kind > KIND_THE_FIEND_MEGACYBER) {
                if (kind >= KIND_DARK_NECROFEAR && kind <= KIND_TEMPEST_DRAGON_RULER_OF_STORMS) {
                    Menu_SetDoStep(STEP_BANISH_COST);
                    return 0;
                }
            } else if (kind == KIND_THE_FIEND_MEGACYBER) {
                action = DUEL.menu.action;
                if (action >= MENU_SUMMON_ITSELF && action <= MENU_SUMMON_ITSELF_DEFENSE) {
                    zone = CALL(Field_FindFreeZone, MENU_PLAYER, 0, in_attack);
                    CALL(Summon_Itself, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, 0, in_attack);
                    goto done;
                }
            } else if (kind == KIND_MASKED_BEAST_DES_GARDIUS) {
                Menu_SetDoStep(STEP_DES_GARDIUS);
                return 0;
            }
        } else {
            if (kind == KIND_SWIFT_GAIA_THE_FIERCE_KNIGHT) {
                Menu_SetDoStep(STEP_SWIFT_GAIA);
                return 0;
            }
            if (kind > KIND_KNIGHT_OF_DESTINY) {
                if (kind == KIND_VALKYRION_THE_MAGNA_WARRIOR) {
                    Menu_SetDoStep(STEP_VALKYRION);
                    return 0;
                }
            } else if (kind == KIND_KNIGHT_OF_DESTINY) {
                Menu_SetDoStep(STEP_KNIGHT_OF_DESTINY);
                return 0;
            } else if (kind >= KIND_SCARY_MOTH &&
                       (kind <= KIND_GREAT_MOTH || kind == KIND_PERFECTLY_ULTIMATE_GREAT_MOTH)) {
                Menu_SetDoStep(STEP_MOTH);
                return 0;
            }
        }
        level = CALL(Card_Level, (uint32_t)DUEL.menu.card) & 0xffff;
        if (level > 6) {
            Menu_SetDoStep(STEP_TWO_TRIBUTES);
            return 0;
        }
        if (level >= 5) {
            Menu_SetDoStep(STEP_ONE_TRIBUTE);
            return 0;
        }
        if (itself == 0) {
            zone = CALL(Field_FindFreeZone, MENU_PLAYER, 0, in_attack);
            CALL(Summon_FromHand, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, 0, in_attack);
            if (uses_summon)
                CALL(Player_ChangeFlag, MENU_PLAYER, 0x11, 1);
        } else {
            zone = CALL(Field_FindFreeZone, MENU_PLAYER, 0, in_attack);
            CALL(Summon_Itself, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, 0, in_attack);
        }
        /* Gilasaurus special summoned lets the other player special summon from the graveyard */
        if ((uint16_t)CALL(Card_Kind, (uint32_t)DUEL.menu.card) == KIND_GILASAURUS) {
            action = DUEL.menu.action;
            if (action >= MENU_SUMMON_ITSELF && action <= MENU_SUMMON_ITSELF_DEFENSE
                && CALL(Selection_Build, 1 - MENU_PLAYER, KIND_GILASAURUS, 0) != 0
                && (int32_t)CALL(Field_CountFreeZones, 1 - MENU_PLAYER) > 0
                && CALL(Player_CanSpecialSummon, 1 - MENU_PLAYER) != 0) {
                zone = CALL(Field_FindFreeZone, MENU_PLAYER, (uint32_t)DUEL.menu.serial);
                uint32_t where = Menu_Place;
                uint32_t effect = (((zone & 0x1f) | ((where & 0xff00) << 7)) | 0x20) << 16 | (uint32_t)DUEL.menu.card;
                CALL(Effect_QueueAlways, effect, (uint32_t)DUEL.menu.serial);
            }
        }
        goto done;

    case STEP_TWO_TRIBUTES: {
        if (!Menu_ByComputer()) {
            CALL(Dialog_SetText, Menu_TextTwoTributes);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            goto next_step;
        }
        uint32_t player = MENU_PLAYER;
        uint32_t first = CALL(Cpu_PickTribute, player, 0xffffffff, (uint32_t)(itself == 0));
        uint32_t second = CALL(Cpu_PickTribute, player, first, (uint32_t)(itself == 0));
        if (first == 0xffffffff || second == 0xffffffff)
            goto cancel;
        /* both tributes at once, a pick holds the player and from bit 8 the zone */
        uint32_t given = ((((second & 1) << 1) | (first & 1)) << 9) | ((second >> 8) & 7);
        given |= 0xc0;
        given = (given << 3) | ((first >> 8) & 7);
        Summon_Target = (given << 16) | (Summon_Target & 0xcfc0ffff);
        goto summon;
    }

    case 2:
        if (Dialog_Answer == 0)
            goto cancel;
        Menu_NextDoStep();
        /* fallthrough */
    case 3:
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(PlaceMarks_ClearBusy);
            Menu_SetDoStep(STEP_TWO_TRIBUTES);
            return 0;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        if (!CALL(Place_CanTributeForSummon, MENU_PLAYER, CURSOR.now.player, CURSOR.now.index) &&
            (itself == 0 || !CALL(Place_CanTribute, MENU_PLAYER, CURSOR.now.player, CURSOR.now.index)))
            return 0;
        if (!CALL(Field_CountFreeZones, MENU_PLAYER)) {
            if (CURSOR.now.player != MENU_PLAYER)
                return 0;
            if (!CALL(Zone_IsUsable, CURSOR.now.player, CURSOR.now.index))
                return 0;
        }
        if (!CALL(Pick_IsConfirmed))
            return 0;
        CALL(Sound_PlayMenu, 1);
        CALL(PlaceMarks_AddHeldTribute, CURSOR.now.player, CURSOR.now.place + CURSOR.now.index);
        Summon_SetTribute(0, CURSOR.now.player, CURSOR.now.index);
        goto next_step;

    case 4:
        Menu_NextDoStep();
        /* fallthrough */
    case 5:
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(PlaceMarks_ClearBusy);
            Menu_SetDoStep(STEP_TWO_TRIBUTES);
            return 0;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        target = Summon_Target;    /* the first tribute can't be picked twice */
        if (CURSOR.now.player == ((target >> 28) & 1) && CURSOR.now.index == ((target >> 16) & 7))
            return 0;
        if (!CALL(Place_CanTributeForSummon, MENU_PLAYER, CURSOR.now.player, CURSOR.now.index) &&
            (itself == 0 || !CALL(Place_CanTribute, MENU_PLAYER, CURSOR.now.player, CURSOR.now.index)))
            return 0;
        if (!CALL(Pick_IsConfirmed))
            return 0;
        CALL(Sound_PlayMenu, 1);
        CALL(PlaceMarks_AddHeldTribute, CURSOR.now.player, CURSOR.now.place + CURSOR.now.index);
        Summon_SetTribute(1, CURSOR.now.player, CURSOR.now.index);
        goto summon;

    case STEP_ONE_TRIBUTE:
        if (Menu_ByComputer()) {
            uint32_t pick = CALL(Cpu_PickTribute, MENU_PLAYER, 0xffffffff, (uint32_t)(itself == 0));
            if (pick == 0xffffffff)
                goto cancel;
            Summon_SetTribute(0, pick, pick >> 8);
            goto summon;
        }
        CALL(Dialog_SetText, Menu_TextOneTribute);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        goto next_step;

    case 0xb:
        if (Dialog_Answer == 0)
            goto cancel;
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(PlaceMarks_ClearBusy);
            Menu_SetDoStep(STEP_ONE_TRIBUTE);
            return 0;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        if (!CALL(Place_CanTributeForSummon, MENU_PLAYER, CURSOR.now.player, CURSOR.now.index) &&
            (itself == 0 || !CALL(Place_CanTribute, MENU_PLAYER, CURSOR.now.player, CURSOR.now.index)))
            return 0;
        if (!CALL(Field_CountFreeZones, MENU_PLAYER)) {
            if (CURSOR.now.player != MENU_PLAYER)
                return 0;
            result = CALL(Zone_IsUsable, CURSOR.now.player, CURSOR.now.index);
            goto check_tribute;
        }
        goto give_tribute;

    case STEP_SUMMON: {
        uint32_t target = Summon_Target;
        /* Summon_Target's tributes as one byte each: zone, the player in bit 4, 0x80 given */
        uint32_t tributes = ((target >> 4) & 0x800000) + ((target >> 10) & 0x100000) + ((target >> 6) & 0x70000);
        uint32_t high = target >> 11;
        tributes |= ((target >> 17) & 0x1000) + (high & 0x700) + (high & 0x8000);
        uint32_t first = (target >> 16) & 7;
        tributes |= ((target >> 24) & 0x10) + (first + ((target >> 18) & 0x80));

        /* the monster goes where one of the tributes was, if it can */
        uint32_t zone;
        if ((target & 0x2000000) && ((target >> 28) & 1) == MENU_PLAYER &&
            CALL(Zone_IsUsable, MENU_PLAYER, first))
            zone = (Summon_Target >> 16) & 7;
        else if ((Summon_Target & 0x4000000) && ((Summon_Target >> 29) & 1) == MENU_PLAYER &&
                 CALL(Zone_IsUsable, MENU_PLAYER, (Summon_Target >> 19) & 7))
            zone = (Summon_Target >> 19) & 7;
        else if ((Summon_Target & 0x8000000) && ((Summon_Target >> 30) & 1) == MENU_PLAYER &&
                 CALL(Zone_IsUsable, MENU_PLAYER, (Summon_Target >> 22) & 7))
            zone = (Summon_Target >> 22) & 7;
        else
            zone = CALL(Field_FindFreeZone, MENU_PLAYER);
        if ((int32_t)zone < 0) {
            CALL(PlaceMarks_ClearBusy);
            goto done;
        }
        if (itself != 0) {
            CALL(Summon_Itself, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, tributes, in_attack);
            goto done;
        }
        CALL(Summon_FromHand, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, tributes, in_attack);
        if (uses_summon)
            CALL(Player_ChangeFlag, MENU_PLAYER, 0x11, 1);
        goto done;
    }

    case STEP_MOTH: {
        uint32_t name = CALL(Card_Name, (uint32_t)DUEL.menu.card);
        CALL(Format_ExpandString, part, 0xd1, name);
        uint32_t moth = CALL(Card_FromKind, KIND_PETIT_MOTH);
        uint32_t moth_name = CALL(Card_Name, moth);
        CALL(Format_ExpandString, text, part, moth_name);
        CALL(Dialog_SetText, text);
        goto next_step;
    }

    case 0x15:
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(Sound_PlayMenu, 2);
            goto cancel;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        for (i = 0; i < 24; i++)
            probe[i] = 0;
        ((Effect *)probe)->id = DUEL.menu.card;
        ((Effect *)probe)->from = DUEL.menu.player;
        result = CALL(Target_GreatMoth, probe,
                      (uint32_t)GAME_VAR(uint8_t, ADDR(Cursor_Index)) << 8 |
                      (uint32_t)GAME_VAR(uint8_t, ADDR(Cursor_Player)));
        goto check_tribute;

    case STEP_KNIGHT_OF_DESTINY: {
        uint32_t knight = CALL(Card_FromKind, (uint32_t)DUEL.menu.picks + KIND_LEGENDARY_KNIGHT_TIMAEUS);
        uint32_t name = CALL(Card_Name, knight);
        CALL(Format_ExpandString, text, 0xd2, name);
        CALL(Dialog_SetText, text);
        goto next_step;
    }

    case 0x1f:
        if (Input_Pressed & INPUT_CANCEL) {
            CALL(PlaceMarks_ClearBusy);
            goto cancel;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        owner = CURSOR.now.player;
        slot = CURSOR.now.index;
        owner_bit = owner & 1;
        wanted = FIELD(uint16_t, &PLACE_OF(owner, slot)->card, 0) & 0xfff;
        player = MENU_PLAYER;
        must_free = 0;
        if (!CALL(Field_CountFreeZones, player)) {
            must_free = 1;
            for (i = (int32_t)DUEL.menu.picks + 1; i < 3; i++) {
                later = CALL(Card_FromKind, (uint32_t)(i + KIND_LEGENDARY_KNIGHT_TIMAEUS)) & 0xffff;
                for (zone = 0; zone < 5; zone++) {
                    if (PLAYERS[player].places[zone].card.id == later
                        && CALL(Place_CanTribute, player, player, zone)
                        && CALL(Zone_IsUsable, player, zone)) {
                        must_free = 0;
                        break;
                    }
                }
            }
        }
        if ((CALL(Card_Kind, wanted) & 0xffff) != (uint32_t)DUEL.menu.picks + KIND_LEGENDARY_KNIGHT_TIMAEUS)
            return 0;
        if (!CALL(Place_CanTribute, player, owner, slot))
            return 0;
        if (must_free) {
            if (owner != player)
                return 0;
            if (!CALL(Zone_IsUsable, owner, slot))
                return 0;
        } else if (owner != player && !PLACE_OF(owner, slot)->face_up) {
            return 0;
        }
        if (!CALL(Pick_IsConfirmed))
            return 0;
        CALL(PlaceMarks_AddHeldTribute, owner, slot);
        pick = DUEL.menu.picks;
        if (pick == 0)
            Summon_SetTribute(0, owner_bit, slot);
        else if (pick == 1)
            Summon_SetTribute(1, owner_bit, slot);
        else if (pick == 2)
            Summon_SetTribute(2, owner_bit, slot);
        DUEL.menu.picks = pick + 1;
        if (DUEL.menu.picks < 3) {
            Menu_PrevDoStep();
            return 0;
        }
        goto summon;

    case STEP_VALKYRION:
        if (!Menu_ByComputer()) {
            uint32_t magnet = CALL(Card_FromKind, Duel_KeyCardKinds[DUEL.menu.picks * 2]);
            uint32_t name = CALL(Card_Name, magnet & 0xffff);
            CALL(Format_ExpandString, text, 0xd3, name);
            CALL(Dialog_SetText, text);
        }
        goto next_step;

    case 0x29:
        wanted = CALL(Card_FromKind, (uint32_t)Duel_KeyCardKinds[6 + DUEL.menu.picks * 2]) & 0xffff;
        player = MENU_PLAYER;
        must_free = 0;
        if (!CALL(Field_CountFreeZones, player)) {
            must_free = 1;
            for (i = (int32_t)DUEL.menu.picks + 1; i < 3; i++) {
                later = CALL(Card_FromKind, (uint32_t)Duel_KeyCardKinds[6 + i * 2]) & 0xffff;
                for (zone = 0; zone < 5; zone++) {
                    if (PLAYERS[player].places[zone].card.id == later
                        && CALL(Place_CanTribute, player, player, zone)
                        && CALL(Zone_IsUsable, player, zone)) {
                        must_free = 0;
                        break;
                    }
                }
            }
        }
        if (Menu_ByComputer()) {
            side = player;
            base_slot = 0;
            if (!must_free) {
                count = PLAYERS[player].hand_count;
                for (index = 0; (int32_t)index < (int32_t)count; index++) {
                    if (PLAYERS[player].hand[index].id == wanted)
                        goto from_hand;
                }
            }
            for (pass = 0; pass < 2; pass++) {
                side = (uint32_t)(pass == 0) ^ player;
                for (index = 0; index < 5; index++) {
                    if (PLACE_OF(side, index)->card.id == wanted && CALL(Place_CanTribute, player, side, index) &&
                        (side == player || PLACE_OF(side, index)->face_up))
                        goto tribute_picked;
                }
            }
            return 0;
        }
        if (Input_Pressed & INPUT_CANCEL) {
            Menu_PrevDoStep();
            return 0;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS | PICK_HAND << 16 | PICK_HAND))
            return 0;
        slot = CURSOR.now.index;
        place = CURSOR.now.place;
        owner = CURSOR.now.player;
        result = CALL(Card_IdAt, owner, place, slot);
        if ((result & 0xffff) != wanted)
            return 0;
        if (must_free || owner != player || place != PLACE_HAND) {
            if ((int32_t)place > 4)
                return 0;
            zone = slot + place;
            if (!CALL(Place_CanTribute, player, owner, zone))
                return 0;
            if (must_free) {
                if (owner != player)
                    return 0;
                if (!CALL(Zone_IsUsable, owner, zone))
                    return 0;
            } else if (owner != player && !PLACE_OF(owner, zone)->face_up) {
                return 0;
            }
        }
        if (!CALL(Pick_IsConfirmed))
            return 0;
        side = owner;
        index = place;
        base_slot = slot;
        goto tribute_picked;

    case 0x2a:
        if (!CALL(Field_CountFreeZones, MENU_PLAYER))
            goto done;
        /* fallthrough */
    case STEP_BANISH_CHECK: {
        uint32_t zone = CALL(Field_FindFreeZone, MENU_PLAYER, 0, in_attack);
        CALL(Summon_Itself, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, 0, in_attack);
        goto done;
    }

    case STEP_BANISH_COST: {
        uint32_t cost = CALL(Card_GraveSummonCost, (uint32_t)DUEL.menu.card);
        uint32_t kind = CALL(Card_Kind, (uint32_t)DUEL.menu.card) & 0xffff;
        uint32_t wanted = 0;    /* number of the message naming what gets banished */
        switch (kind) {
        case KIND_DARK_NECROFEAR: wanted = 0x1f7; break;
        case KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING: wanted = 0x213; break;
        case KIND_BLASTER_DRAGON_RULER_OF_INFERNOS: wanted = 0x216; break;
        case KIND_TIDAL_DRAGON_RULER_OF_WATERFALLS: wanted = 0x215; break;
        case KIND_REDOX_DRAGON_RULER_OF_BOULDERS: wanted = 0x217; break;
        case KIND_TEMPEST_DRAGON_RULER_OF_STORMS: wanted = 0x218; break;
        default: break;
        }
        DUEL.menu.picks = cost;
        if (CALL(Player_HasMark, MENU_PLAYER, KIND_SPIRIT_ELIMINATION)) {
            if ((int32_t)cost >= 2) {
                CALL(Format_ExpandString, part, 0xd6, wanted);
                CALL(Format_PercentD, text, part, cost);
            } else {
                CALL(Format_ExpandString, text, 0xd8, wanted);
            }
            Menu_SetDoStep(STEP_BANISH_FIELD);
        } else {
            if ((int32_t)cost >= 2) {
                CALL(Format_ExpandString, part, 0xd7, wanted);
                CALL(Format_PercentD, text, part, cost);
            } else {
                CALL(Format_ExpandString, text, 0xd9, wanted);
            }
            Menu_NextDoStep();
        }
        if (!Menu_ByComputer())
            CALL(Dialog_SetText, text);
        return 0;
    }

    case 0x33:
        if (!Menu_ByComputer()) {
            uint32_t where = Menu_Place;
            uint32_t kind = CALL(Card_Kind, (uint32_t)DUEL.menu.card);
            CALL(Selection_Open, (where >> 8) & 1, (where & 0xff) + 6, kind & 0xffff, 0);
        }
        DUEL.menu.picks = 0;
        Menu_NextDoStep();
        return 0;

    case 0x34: {
        uint32_t cost = CALL(Card_GraveSummonCost, (uint32_t)DUEL.menu.card);
        DUEL.menu.picks++;
        uint32_t pick = DUEL.menu.picks;
        if ((int32_t)pick > (int32_t)cost) {
            goto next_step;
        }
        if (!Menu_ByComputer())
            CALL(Selection_FindIndexByNumber, pick);
        else if ((int32_t)CALL(Cpu_PickCard, MENU_PLAYER, (uint32_t)DUEL.menu.card, 0) < 0)
            goto cancel;
        uint32_t card = CALL(Table_GetEntry, 0);
        CALL(Grave_Banish, MENU_PLAYER, card, 0);
        return 0;
    }

    case STEP_BANISH_FIELD: {
        if (Menu_ByComputer()) {
            CURSOR.now.player = MENU_PLAYER;
            CURSOR.now.index = CALL(Rand_Range, 5);
        } else if (!CALL(Pick_ClickedOn, MONSTERS)) {
            return 0;
        }
        uint32_t fits;
        uint32_t kind = CALL(Card_Kind, (uint32_t)DUEL.menu.card);
        if ((uint16_t)kind == KIND_DARK_NECROFEAR) {
            uint32_t race = CALL(Monster_Race, CURSOR.now.player, CURSOR.now.index);
            fits = (uint16_t)race == 3;
        } else {
            uint32_t attribute = CALL(Monster_Attribute, CURSOR.now.player, CURSOR.now.index);
            uint32_t wanted = CALL(Card_Attribute, (uint32_t)DUEL.menu.card);
            fits = (uint16_t)attribute == (uint16_t)wanted;
        }
        if (!fits)
            return 0;
        if (!Menu_ByComputer() && !CALL(Pick_IsConfirmed))
            return 0;
        CALL(Place_Banish, CURSOR.now.player, CURSOR.now.index, 0);
        DUEL.menu.picks--;
        if (DUEL.menu.picks != 0)
            return 0;
        Menu_SetDoStep(STEP_BANISH_CHECK);
        return 0;
    }

    case STEP_DES_GARDIUS: {
        uint32_t card = CALL(Card_FromKind, KIND_GRAND_TIKI_ELDER);
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, part, 0xda, name);
        uint32_t other = CALL(Card_FromKind, KIND_MELCHID_THE_FOUR_FACE_BEAST);
        uint32_t other_name = CALL(Card_Name, other);
        CALL(Format_ExpandString, text, part, other_name);
        CALL(Dialog_SetText, text);
        goto next_step;
    }

    case 0x51: {
        if (Input_Pressed & INPUT_CANCEL) {
            Menu_SetDoStep(STEP_DES_GARDIUS);
            CALL(PlaceMarks_ClearBusy);
            return 0;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        uint32_t owner = CURSOR.now.player;
        uint32_t zone = CURSOR.now.place + CURSOR.now.index;
        if (!CALL(Place_CanTribute, MENU_PLAYER, owner, zone))
            return 0;
        uint32_t card = FIELD(uint16_t, &PLACE_OF(owner, zone)->card, 0) & 0xfff;
        if ((uint16_t)CALL(Card_Kind, card) != KIND_GRAND_TIKI_ELDER &&
            (uint16_t)CALL(Card_Kind, card) != KIND_MELCHID_THE_FOUR_FACE_BEAST)
            return 0;
        if (!CALL(Pick_IsConfirmed))
            return 0;
        CALL(Sound_PlayMenu, 1);
        CALL(PlaceMarks_AddHeldTribute, owner, zone);
        Summon_SetTribute(0, CURSOR.now.player, CURSOR.now.index);
        goto next_step;
    }

    case 0x52:
        CALL(Dialog_SetText, Menu_TextSecondTribute);
        goto next_step;

    case 0x53: {
        if (Input_Pressed & INPUT_CANCEL) {
            Menu_SetDoStep(STEP_DES_GARDIUS);
            CALL(PlaceMarks_ClearBusy);
            return 0;
        }
        if (!CALL(Pick_ClickedOn, BOTH_MONSTERS))
            return 0;
        uint32_t target = Summon_Target;
        uint32_t owner = CURSOR.now.player;
        uint32_t zone = CURSOR.now.place + CURSOR.now.index;
        if (owner == ((target >> 28) & 1) && zone == ((target >> 16) & 7))
            return 0;
        if (!CALL(Place_CanTribute, MENU_PLAYER, owner, zone) || !CALL(Pick_IsConfirmed))
            return 0;
        CALL(Sound_PlayMenu, 1);
        CALL(PlaceMarks_AddHeldTribute, owner, zone);
        Summon_SetTribute(1, CURSOR.now.player, CURSOR.now.index);
        goto summon;
    }

    case STEP_SWIFT_GAIA:
        if (in_attack == 0 || PLAYERS[MENU_PLAYER].hand_count != 1 || !CALL(Field_CountFreeZones, MENU_PLAYER)) {
            Dialog_Answer = 0;
        } else if ((int32_t)CALL(Field_CountTributesForSummon, MENU_PLAYER, 0xffffffff) < 2) {
            Dialog_Answer = 1;
        } else {
            uint32_t name = CALL(Card_Name, (uint32_t)DUEL.menu.card);
            CALL(Format_ExpandString, text, 0x72, name);
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        }
        goto next_step;

    case 0x5b: {
        if (Dialog_Answer == 0) {
            Menu_SetDoStep(STEP_TWO_TRIBUTES);
            return 0;
        }
        uint32_t zone = CALL(Field_FindFreeZone, MENU_PLAYER, 0, 1);
        CALL(Summon_FromHand, MENU_PLAYER, (uint32_t)DUEL.menu.index, zone, 0, 1);
        if (uses_summon)
            CALL(Player_ChangeFlag, MENU_PLAYER, 0x11, 1);
        goto done;
    }

    default:
        goto cancel;
    }

check_tribute:
    if (result == 0)
        return 0;
give_tribute:
    if (!CALL(Pick_IsConfirmed))
        return 0;
    CALL(Sound_PlayMenu, 1);
    CALL(PlaceMarks_AddHeldTribute, CURSOR.now.player, CURSOR.now.place + CURSOR.now.index);
    Summon_SetTribute(0, CURSOR.now.player, CURSOR.now.index);
    goto summon;

tribute_picked:
    if (index == PLACE_HAND) {
        index = base_slot;
        goto from_hand;
    }
    CALL(Place_Tribute, side, base_slot + index);
    goto count_pick;

from_hand:
    if ((int32_t)index < (int32_t)DUEL.menu.index)
        DUEL.menu.index--;
    result = CALL(Card_At, side, PLACE_HAND, index, 0);
    CALL(Hand_SendToGrave, side, result, 0);
count_pick:
    DUEL.menu.picks++;
    if (DUEL.menu.picks >= 3)
        goto next_step;
    Menu_PrevDoStep();
    return 0;

summon:
    Menu_SetDoStep(STEP_SUMMON);
    return 0;
next_step:
    Menu_NextDoStep();
    return 0;
cancel:
    DUEL.menu.state &= 0xfffd;
    return 0;
done:
    DUEL.menu.state &= 0xfffd;
    return 1;
}
