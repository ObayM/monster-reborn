#include "../decomp.h"

/* selects and dispatches an event based on a global flag and card values */
GAME_FN(0x403800, CDECLCALL, void, BustUp_OnSummon, (uint32_t param_1, uint32_t param_2)) {
    uint16_t v;

    if (param_1 == ((~Duel_Seats) & 1)) {
        uint32_t id = CALL(Card_FromKind, param_2);
        v = (uint16_t)CALL(Card_Attack, id);
        if (v < 2000) return;

        id = CALL(Card_FromKind, param_2);
        v = (uint16_t)CALL(Card_Level, id);
        if (v <= 4) return;

        {
            uint32_t obj = CALL(Mem_Alloc, 0xbc);
            if (obj != 0) {
                uint32_t res = CALL(BustUpReaction_Construct, (uint8_t *)obj, STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058, 1);
                CALL(DuelField_AddOverlay, res);
            } else {
                CALL(DuelField_AddOverlay, 0);
            }
        }
    } else {
        uint32_t id = CALL(Card_FromKind, param_2);
        v = (uint16_t)CALL(Card_Attack, id);
        if (v < 0x960) return;

        {
            uint32_t obj = CALL(Mem_Alloc, 0x18);
            if (obj != 0) {
                CALL(ScreenObject_Construct, (void *)obj, 1);
                FIELD(uint32_t, obj, 0x10) = 0x10000036;
                FIELD(uint32_t, obj, 0x14) = 0;
                FIELD(uint32_t, obj, 0x00) = ADDR(SoundCue_Vtable);
                CALL(Sound_Play, 0x10000036, 0);
                CALL(DuelField_AddOverlay, obj);
            } else {
                CALL(DuelField_AddOverlay, 0);
            }
        }
    }
}
