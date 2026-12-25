#include "../types/duel.h"

/* Monster Reincarnation: before the end phase it only places its mark on the monster, in the end
 * phase it has the marked monster picked and returns it to the hand */
GAME_FN(0x590080, CDECLCALL, uint16_t, Run_MonsterReincarnation, (Effect *effect)) {
    /* the phase sits in bits 1 to 3 of the byte, 0x0a is the end phase */
    if ((Duel_Phase & 0x0e) != 0x0a) {
        /* bit 2 of the flags byte: the effect is negated */
        if (FIELD(uint8_t, effect, 4) & 4)
            return 0;
        CALL(Player_AddMark, effect->player, effect->id, LINK_MARK);
        return 0;
    }

    switch (Ask_RunStep) {
    case 0x7e: {
        uint32_t card = CALL(Table_GetEntry);
        CALL(Grave_ToHandBy, effect, effect->player, card);
        return 0x78;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        CALL(Selection_Open, effect->player, 6, kind, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t kind = CALL(Card_Kind, effect->id);
        uint32_t count = CALL(Selection_Build, effect->player, kind, 0);
        if (count == 0)
            return 0;
        /* bit 1 + player of the byte: bit n says the computer plays player n */
        if ((((uint32_t)Duel_Seats) >> 1 >> effect->player) & 1) {
            CALL(Cpu_PickCard, effect->player, effect->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, STR(0x4d, "Select a @2Monster@0 to be returned to your @2hand@0."));
        return 0x7f;
    }
    }
    return 0;
}
