#include "../decomp.h"

/* the id of the card whose effect this is */
static uint32_t Effect_CardId(uint8_t *effect) {
    return *(volatile uint16_t *)(effect + 0);
}

/* who the effect belongs to, 0 or 1 */
static uint32_t Effect_Player(uint8_t *effect) {
    return (uint32_t)(*(volatile uint8_t *)(effect + 2) & 1u);
}

/* true unless the computer plays the effect's owner */
static int Human_Plays(uint8_t *effect) {
    uint8_t seats = GAME_VAR(volatile uint8_t, ADDR(Duel_Seats));
    uint32_t seat_bit;

    seats >>= 1;
    seat_bit = (uint32_t)seats & 3u;
    if (Effect_Player(effect) != 0)
        seat_bit >>= 1;
    return (((uint8_t)(~seat_bit)) & 1u) != 0;
}

/* Last Will: after one of your monsters is destroyed, special summon a monster from your deck */
GAME_FN(0x589610, CDECLCALL, uint16_t, Run_LastWill, (uint8_t *effect)) {
    uint16_t from = *(volatile uint16_t *)(effect + 2);
    uint32_t result;
    uint32_t kind;

    if ((from & 0x3000) != 0x2000) {
        CALL(Player_AddMark, (uint32_t)(from & 1), Effect_CardId(effect), 3);
        if (Human_Plays(effect))
            CALL(Dialog_SetText, 0xa2);
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7c:
        result = ((uint32_t)from << 15) | 0x60;
        CALL(Event_Post, result, 0, 0, 0);
        return 0;

    case 0x7e:
        result = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, Effect_Player(effect), result, 1, 0, 0xd, (uint32_t)(from & 1));
        return 0x7d;

    case 0x7f:
        result = CALL(Card_Kind, Effect_CardId(effect)) & 0xffff;
        CALL(Selection_Open, Effect_Player(effect), 6, result, 0);
        return 0x7e;

    case 0x80:
        result = CALL(Player_CanSpecialSummon, (uint32_t)(from & 1));
        if (result != 0) {
            result = CALL(Field_CountFreeZones, Effect_Player(effect));
            if (result != 0) {
                kind = CALL(Card_Kind, Effect_CardId(effect));
                result = CALL(Selection_Build, Effect_Player(effect), kind, 0);
                if (result != 0) {
                    kind = CALL(Card_Kind, (result & 0xffff0000u) | Effect_CardId(effect)) & 0xffff;
                    CALL(Player_DropMark, Effect_Player(effect), kind, 0);
                    if (Human_Plays(effect))
                        CALL(Dialog_SetText, 0x30);
                    return 0x7f;
                }
            }
        }
        return 0;

    default:
        return 0;
    }
}
