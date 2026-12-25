#include "../cards.h"

/* Time Wizard: call a coin toss. Right destroys the other side's monsters, wrong your own, and costs half their attack */
#define OWN(card) (EFFECT_AT(card) << 15)
#define PICKED_PLAYER Cursor_Player
#define PICKED_PLACE (Cursor_Place + Cursor_Index)
GAME_FN(0x5835f0, CDECLCALL, uint16_t, Run_TimeWizard, (uint8_t *effect))
{
    if (effect[4] & 4) return 0;
    char with[0x100], line[0x100];
    uint32_t id, extra;   /* the owner is read anew each time, calls may change it */
    switch (Ask_RunStep) {
    case 0x80:
        send_message(OWN(effect) | 0x94, EFFECT_AT(effect) >> 1 & 0x1f, 0, 0);
        if (COMPUTER(OWNER(effect))) ANSWER = CALL(Rand_Range, 2);
        else { SHOW(0x38); YES_OR_NO(7, 0); }
        return 0x7f;
    case 0x7f: {
        uint32_t thrown = CALL(Rand_Range, 2), total = 0;
        CALL(Event_Post, (uint16_t)(OWN(effect) | 0xe0), ANSWER, thrown, EFFECT_AT(effect) >> 1 & 0x1f);
        if (thrown == ANSWER) {
            CALL(Field_DestroyBy, effect, 0x1f << (16 - OWNER(effect) * 16));
            if ((int)CALL(Field_CountFreeZones, OWNER(effect)) <= 0 || (int)CALL(Selection_Build, OWNER(effect), 0xf, 0) <= 0
                || !CALL(Player_CanSpecialSummon, OWNER(effect)) || CALL(Field_CountActiveBoth, 0x58a))
                return 10;
            return CALL(Field_CountActive, OWNER(effect), 0x22) || CALL(Field_CountActive, OWNER(effect), 0x4ba)
                || CALL(Field_CountActive, OWNER(effect), 0x7f2) ? 0x78 : 10;
        }
        for (uint32_t i = 0; i < 5; i++)
            if (ID(PLACE(OWNER(effect), i)))
                total += CALL(Monster_Attack, OWNER(effect), i);
        CALL(Field_DestroyBy, effect, 0x1f << OWNER(effect) * 16);
        total = CALL(Half_RoundDown, total);
        CALL(Player_TakeDamage, OWNER(effect), total);
        return 10;
    }
    case 0x78:
        if (COMPUTER(OWNER(effect))) { ANSWER = 0; return 0x77; }
        id = CALL(Card_FromKind, 0x22);
        CALL(Format_ExpandString, with, 0x39, CALL(Card_Name, id));
        id = CALL(Card_FromKind, 0x4b2);
        CALL(Format_ExpandString, line, with, CALL(Card_Name, id));
        SHOW(line);
        YES_OR_NO(1, 0);
        return 0x77;
    case 0x77:
        if (!ANSWER) return 10;
        id = CALL(Card_FromKind, 0x22);
        SHOW_NAME(0x100, 0x13, id);
        return 0x6d;
    case 0x6d:
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t player = PICKED_PLAYER, place = PICKED_PLACE;
            uint8_t *card = PLACE(player, place);
            id = ID(card);
            if (CALL(Place_CanTribute, OWNER(effect), player, place) && (player == OWNER(effect) || card[6] & 2)
                && CALL(Card_SameName, id, CALL(Card_FromKind, 0x22)) && CALL(Pick_IsConfirmed)) {
                CALL(Place_Tribute, player, place);
                return 0x64;
            }
        }
        return CANCELLED ? 0x77 : 0x6d;
    case 0x64: CALL(Selection_Open, OWNER(effect), 6, 0xf, 0); return 0x63;
    case 0x63:
        if (CALL(Selection_GetPickedType) == 1) {
            id = CALL(Table_GetEntry);
            extra = CALL(Hand_FindCard, OWNER(effect), id);
            id = CALL(Table_GetEntry, 1, 1, 0xb, extra);
            CALL(Summon_SpecialAsk, OWNER(effect), id, 1, 1, 0xb, extra);
        } else if (CALL(Selection_GetPickedType) == 2) {
            extra = OWNER(effect);
            id = CALL(Table_GetEntry, 1, 1, 0xd, extra);
            CALL(Summon_SpecialAsk, OWNER(effect), id, 1, 1, 0xd, extra);
        }
        return 0x61;
    case 0x61:
        if ((int)CALL(Selection_Build, OWNER(effect), 0x4b2, 0) <= 0) return 10;
        SHOW(0x3c);
        return 0x60;
    case 0x60: CALL(Selection_Open, OWNER(effect), 6, 0x4b2, 0); return 0x5f;
    case 0x5f:
        id = KIND(ID(CALL(Table_GetEntry)));
        if (CALL(CardBank_FindAndPost, OWNER(effect), id)) {
            send_message(OWN(effect) | 0x1f, id, COUNT(OWNER(effect), 4) & 0xff, 0);
            send_message(OWN(effect) | 0x60, 0, 0, 0);
        }
        return 10;
    }
    return 0;
}
