#include "../types/chain.h"
#include "../types/cursor.h"

/* Dust Tornado: destroys a Spell or Trap card on the table; a card from the hand may be set with it */
GAME_FN(0x58a2c0, CDECLCALL, uint16_t, Run_DustTornado, (Effect *effect)) {
    if (effect->negated)
        return 0;
    switch (CHAIN_STATE.run_step) {
    case 0x7d:
        CALL(Hand_ActivateSpell, (uint32_t)(FIELD(uint8_t, effect, 2) & 1),
                   (uint32_t)Question_Result, 0);
        break;
    case 0x7e:
        if (Dialog_Answer != 0) {
            CALL(Question_HandCard, (uint32_t)(FIELD(uint8_t, effect, 2) & 1),
                       effect->id);
            return 0x7d;
        }
        break;
    case 0x7f:
        if (((const uint8_t *)ADDR(Player_HandCount))[(FIELD(uint8_t, effect, 2) & 1) * 0xd44] != 0 &&
            (int32_t)CALL(Field_FindFreeSpellZone, (uint32_t)(FIELD(uint8_t, effect, 2) & 1)) != -1) {
            uint32_t player = FIELD(uint8_t, effect, 2) & 1;
            if (((const uint8_t *)ADDR(Player_HandCount))[player * 0xd44] != 0) {
                int32_t hand_index = 0;
                uint32_t entry = player;
                for (;;) {
                    entry = ((const uint32_t *)ADDR(Player_Hand))[hand_index + entry * 0x351];
                    int32_t result = (int32_t)CALL(Card_IsMonster, entry & 0xfff);
                    if (result == 0) {
                        result = (int32_t)CALL(Card_IsUnplayable, entry & 0xfff);
                        if (result == 0)
                            break;
                    }
                    hand_index = hand_index + 1;
                    entry = FIELD(uint8_t, effect, 2) & 1;
                    if ((int32_t)(uint32_t)((const uint8_t *)ADDR(Player_HandCount))[entry * 0xd44] <= hand_index)
                        return 0;
                }
                if ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >>
                     (FIELD(uint8_t, effect, 2) & 1) & 1) == 0) {
                    CALL(Dialog_SetText, STR(0x2d, "Do you wish to set Spell/Trap cards on the Field?"));
                    CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                    return 0x7e;
                }
                Dialog_Answer = 0;
                return 0x7e;
            }
        }
        break;
    case 0x80: {
        uint32_t spot = (uint32_t)effect;
        if ((int32_t)CALL(Effect_TargetIsThere, (uint32_t)effect, 0, (uint32_t)&spot) != 0) {
            CALL(Place_DestroyBy, (uint32_t)effect, spot & 0xff, (spot >> 8) & 0xff);
        }
        return 0x7f;
    }
    }
    return 0;
}
