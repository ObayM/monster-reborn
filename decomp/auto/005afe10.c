#include "../decomp.h"

/* fills the selection with up to maxCount cards, chosen by the computer */
GAME_FN(0x5afe10, CDECLCALL, uint32_t, Cpu_PickCards, (uint32_t player, uint32_t card, uint32_t reason, int32_t maxCount)) {
    uint32_t kind = CALL(Card_Kind, card);
    int32_t offered = (int32_t)CALL(Selection_Build, player, kind, reason & 0xffff);
    int32_t count = 0;

    if (maxCount > 0) {
        while (count < offered) {
            int32_t pick = (int32_t)CALL(Cpu_ChooseFromSelection, player, card, reason);
            if (pick < 0) break;
            CALL(Selection_Pick, pick);
            count++;
            CALL(Selection_SetNumber, pick, count);
            if (count >= maxCount) break;
        }
    }

    Dialog_Answer = (uint16_t)count;
    return (uint32_t)count;
}
