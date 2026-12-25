#include "../types/cursor.h"
#include "../types/std.h"

/* fills the list of cards to pick from and shows it; reasons the computer handles itself go to Cpu_PickCard(s) */
GAME_FN(0x40c940, CDECLCALL, void, Selection_Open, (uint32_t player, int32_t why, uint32_t kind, uint32_t extra)) {
    SELECTION.player = player & 1;
    SELECTION.why = why;
    SELECTION.picked = 0;
    CALL(MemZero, &SELECTION.cards, sizeof(SELECTION.cards));
    CALL(MemZero, &SELECTION.marks, sizeof(SELECTION.marks));

    uint32_t computer_plays = ((((uint32_t)Duel_Seats >> 1) & 3u) >> (player & 31u)) & 1u;
    if (why < 6 || computer_plays == 0) {
        CALL(Selection_Build, player, kind, extra);

        uint32_t item = 0;
        uint32_t list = CALL(Mem_Alloc, 0x2b4);
        if (list != 0) {
            item = CALL(DuelList_Construct, list, player, (uint32_t)why);
        }

        uint32_t *pick_list = (uint32_t *)((uint8_t *)DuelField_Instance + 0x1304);
        VCALL(pick_list, 4);
        if (item != 0) {
            pick_list[1] = item;
            pick_list[3] = (uint32_t)pick_list;
            pick_list[2] = (uint32_t)pick_list;
        }
        return;
    }

    if (why == 6) {
        uint32_t card = CALL(Card_FromKind, kind);
        CALL(Cpu_PickCard, player, card, extra);
        return;
    }

    uint32_t max_count;
    if (why <= 0x16) {
        max_count = (uint32_t)(why - 6);
    } else {
        if (why < 0x18 || why > 0x27) {
            return;
        }
        max_count = (uint32_t)(why - 0x17);
    }

    uint32_t card = CALL(Card_FromKind, kind);
    CALL(Cpu_PickCards, player, card, extra, max_count);
}
