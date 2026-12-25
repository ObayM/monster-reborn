#include "../decomp.h"

/* Updates flags 2..5 from game state, then syncs per-slot flag 0x20 for both sides; returns 1 if anything changed */
GAME_FN(0x598d70, CDECLCALL, uint32_t, sub_598d70, (void)) {
    uint32_t uVar5 = 0;
    uint32_t esi = (GAME_VAR(uint32_t, Duel_Flags) >> 0x13) & 1;
    uint32_t local_8 = 0;
    uint32_t local_4 = 0;
    uint32_t b6 = 0;
    uint32_t b7 = 0;

    if (CALL(Field_CountActiveBoth, 0x2ef) != 0) {
        local_4 = 1;
    } else if (esi == 0) {
        if (CALL(Field_CountFaceUpBoth, 0x409) != 0) {
            local_4 = 1;
        } else {
            if (CALL(Field_CountFaceUpBoth, 0x482) != 0) b6 = 1;
            if (CALL(Field_CountFaceUpBoth, 0x601) != 0) b7 = 1;
            if (CALL(Field_CountFaceUpBoth, 0x5fa) != 0) uVar5 = 1;
        }
    }

    CALL(Duel_ChangeFlag, 3, local_4);
    CALL(Duel_ChangeFlag, 2, b6);
    CALL(Duel_ChangeFlag, 4, b7);
    CALL(Duel_ChangeFlag, 5, uVar5);

    for (int32_t side = 0; side < 2; side++) {
        uint32_t base = Place_Card + (uint32_t)(side & 1) * 0x351 * 4;
        for (int32_t i = 0; i <= 10; i++, base += 0x90) {
            uint32_t v = GAME_VAR(uint32_t, base) & 0xfff;
            if (v != 0 && (GAME_VAR(uint8_t, base + 6) & 2) != 0) {
                uint32_t r = CALL(Card_IsNegated, side, i, v);
                uint8_t al = GAME_VAR(uint8_t, base + 0x8c);
                if (r == 0) {
                    if (al & 0x20) {
                        CALL(Place_ChangeFlag, side, i, 5, 0);
                        local_8 = 1;
                        CALL(Card_DispatchEvent, side, i);
                    }
                } else if (!(al & 0x20)) {
                    CALL(Place_ChangeFlag, side, i, 5, 1);
                    local_8 = 1;
                }
            }
        }
    }
    return local_8;
}
