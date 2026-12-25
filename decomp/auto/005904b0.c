#include "../decomp.h"

/* state of the Summoner of Illusions: which player it works for and the card it brings out */
typedef struct {
    uint16_t value;      /* 0x00  the card */
    uint8_t player;      /* 0x02  only the lowest bit is used */
    uint8_t pad_03;      /* 0x03 */
    uint8_t flags;       /* 0x04 */
} StateObj_5904b0;
_Static_assert(offsetof(StateObj_5904b0, value) == 0 && offsetof(StateObj_5904b0, player) == 2 &&
               offsetof(StateObj_5904b0, flags) == 4, "StateObj_5904b0");

/* asks the player for a fusion monster to special summon, step by step */
GAME_FN(0x5904b0, CDECLCALL, uint16_t, Run_SummonerOfIllusions, (StateObj_5904b0 *self)) {
    if (self->flags & 4) {
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7a:
        CALL(Event_AddLink, self->player & 1, self->value,
             Ask_RunCount << 8 | (self->player & 1), 0xc);
        return 0x78;

    case 0x7b:
    case 0x7c: {
        Ask_RunCount = (uint8_t)CALL(Field_FindFreeZone, self->player & 1);
        uint32_t side = self->player & 1;
        uint32_t entry = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, self->player & 1, entry, 1, 0, 0xc, side);
        return 0x7a;
    }

    case 0x7d: {
        uint32_t kind = CALL(Card_Kind, self->value);
        CALL(Selection_Open, self->player & 1, 6, kind & 0xffff, 0);
        return 0x7c;
    }

    case 0x80:
        if (CALL(Player_CanSpecialSummon, self->player & 1) != 0) {
            if (CALL(Field_CountFreeZones, self->player & 1) != 0) {
                uint32_t kind = CALL(Card_Kind, self->value);
                if (CALL(Selection_Build, self->player & 1, kind, 0) != 0) {
                    uint32_t player = self->player & 1;
                    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
                    if (((seats >> 1 & 3) >> player) & 1) {   /* the computer plays this player */
                        CALL(Cpu_PickCard, player, self->value, 0);
                        return 0x7c;
                    }
                    CALL(Dialog_SetText, 0x1a);
                    return 0x7d;
                }
            }
        }
        break;
    }

    return 0;
}
