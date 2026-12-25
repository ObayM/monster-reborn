#include "../types/duel.h"

/* Wroughtweiler's effect: picks a monster and moves it from the graveyard to the hand. */
GAME_FN(0x590a20, CDECLCALL, uint16_t, Run_Wroughtweiler, (Effect *effect)) {
    if (effect->negated) return 0;

    uint32_t state = Ask_RunStep;
    uint32_t player = effect->player;

    switch (state) {
    case 0x7c:
    case 0x7d:
        if (!IS_COMPUTER(player)) {
            CALL(Selection_FindIndexByNumber, (state == 0x7c) + 1);
        } else {
            CALL(Cpu_PickCard, player, effect->id, 0);
        }
        uint32_t entry = CALL(Table_GetEntry);
        CALL(Grave_ToHandBy, effect, effect->player, entry);
        return Ask_RunStep - 1;
    case 0x7e: {
        uint32_t kind = CALL(Card_Kind, effect->id);
        CALL(Selection_Open, player, 8, kind & 0xffff, 0);
        return 0x7d;
    }
    case 0x7f:
        if (!IS_COMPUTER(player)) {
            CALL(Dialog_SetText, 0x58);
            return 0x7e;
        }
        return 0x7d;
    case 0x80: {
        int32_t count = (int32_t)CALL(Selection_Build, player, KIND_WROUGHTWEILER, 0);
        return count > 1 ? 0x7f : 0;
    }
    default:
        return 0;
    }
}
