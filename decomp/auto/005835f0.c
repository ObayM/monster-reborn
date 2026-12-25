#include "../cards.h"

/* Graceful Dice's kind of effect: call it, throw, and the winner may pick one of the other's cards. Returns the next step */
#define OWN(card) (EFFECT_AT(card) << 15)
#define PICKED_PLAYER GAME_VAR(uint32_t, 0xa55044)
#define PICKED_PLACE (GAME_VAR(uint32_t, 0xa55048) + GAME_VAR(uint32_t, 0xa5504c))
GAME_FN(0x5835f0, CDECLCALL, uint16_t, Effect_5835f0, (uint8_t *effect))
{
    if (effect[4] & 4) return 0;
    char with[0x100], line[0x100];
    uint32_t id, extra;   /* the owner is read anew each time, calls may change it */
    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x80:
        send_message(OWN(effect) | 0x94, EFFECT_AT(effect) >> 1 & 0x1f, 0, 0);
        if (COMPUTER(OWNER(effect))) ANSWER = CALL(Rand_Range, 2);
        else { SHOW(0x38); YES_OR_NO(7, 0); }
        return 0x7f;
    case 0x7f: {
        uint32_t thrown = CALL(Rand_Range, 2), total = 0;
        CALL(Event_Post_5b9170, (uint16_t)(OWN(effect) | 0xe0), ANSWER, thrown, EFFECT_AT(effect) >> 1 & 0x1f);
        if (thrown == ANSWER) {
            CALL(sub_576940, effect, 0x1f << (16 - OWNER(effect) * 16));
            if ((int)CALL(Field_CountFreeZones, OWNER(effect)) <= 0 || (int)CALL(Selection_Build, OWNER(effect), 0xf, 0) <= 0 || !CALL(Player_CanSpecialSummon, OWNER(effect)) || CALL(Field_CountActiveBoth, 0x58a)) return 10;
            return CALL(Field_CountActive, OWNER(effect), 0x22) || CALL(Field_CountActive, OWNER(effect), 0x4ba) || CALL(Field_CountActive, OWNER(effect), 0x7f2) ? 0x78 : 10;
        }
        for (uint32_t i = 0; i < 5; i++) if (ID(PLACE(OWNER(effect), i))) total += CALL(Monster_Attack, OWNER(effect), i);
        CALL(sub_576940, effect, 0x1f << OWNER(effect) * 16);
        total = CALL(ScaledParam_5be070, total);
        CALL(sub_5784e0, OWNER(effect), total);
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
        if (CALL(sub_5aa440, 0xf000f0)) {
            uint32_t player = PICKED_PLAYER, place = PICKED_PLACE;
            uint8_t *card = PLACE(player, place);
            id = ID(card);
            if (CALL(Place_CanTribute, OWNER(effect), player, place) && (player == OWNER(effect) || card[6] & 2) && CALL(Card_SameName, id, CALL(Card_FromKind, 0x22)) && CALL(sub_5aa480)) {
                CALL(CheckFlag_577b30, player, place);
                return 0x64;
            }
        }
        return CANCELLED ? 0x77 : 0x6d;
    case 0x64: CALL(sub_40c940, OWNER(effect), 6, 0xf, 0); return 0x63;
    case 0x63:
        if (CALL(sub_40cac0) == 1) {
            id = CALL(Table_GetEntry);
            extra = CALL(Table_FindMatch, OWNER(effect), id);
            id = CALL(Table_GetEntry, 1, 1, 0xb, extra);
            CALL(sub_5adb10, OWNER(effect), id, 1, 1, 0xb, extra);
        } else if (CALL(sub_40cac0) == 2) {
            extra = OWNER(effect);
            id = CALL(Table_GetEntry, 1, 1, 0xd, extra);
            CALL(sub_5adb10, OWNER(effect), id, 1, 1, 0xd, extra);
        }
        return 0x61;
    case 0x61:
        if ((int)CALL(Selection_Build, OWNER(effect), 0x4b2, 0) <= 0) return 10;
        SHOW(0x3c);
        return 0x60;
    case 0x60: CALL(sub_40c940, OWNER(effect), 6, 0x4b2, 0); return 0x5f;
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
