#include "../types/duel.h"

/* Lets the player pick monsters from the graveyard for Backup Soldier. */
GAME_FN(0x595d60, CDECLCALL, uint32_t, Ask_BackupSoldier, (Effect *effect)) {
    uint32_t step_word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    switch ((uint8_t)(step_word & 0xffu)) {
    case 0: {
        effect->flags &= 0x1fff;
        if (CALL(Selection_Build, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), KIND_BACKUP_SOLDIER, 0) == 0)
            return 1;
        break;
    }
    case 1: {
        uint8_t computer = (uint8_t)((Duel_Seats >> 1) & 3u);
        uint8_t shifted = (uint8_t)(computer >> (FIELD(uint8_t, effect, 2) & 1));
        if ((uint8_t)(~shifted) & 1u)
            CALL(Dialog_SetText, STR(0x37, "Select a Monster card that you wish to add to your hand."));
        break;
    }
    case 2: {
        CALL(Selection_Open, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), 0x1a, KIND_BACKUP_SOLDIER, 0);
        uint32_t g2 = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
        uint16_t low = (uint16_t)(uint8_t)((uint8_t)(g2 & 0xffu) + 1u);
        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (g2 & 0xffff0000u) | (uint32_t)low;
        return 0;
    }
    case 3: {
        uint8_t a = (uint8_t)(step_word & 0xffu);
        uint16_t u1 = (uint16_t)((step_word & 0xff00u) + 0x100u);
        uint16_t u2 = (uint16_t)(u1 ^ (uint16_t)a);
        uint8_t b = (uint8_t)((step_word >> 8) & 0xffu);

        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (step_word & 0xffff0000u) | (uint32_t)u2;

        if ((uint16_t)b < Dialog_Answer) {
            uint32_t pu = CALL(Selection_GetEntryByNumber, (uint32_t)(u1 >> 8));
            uint32_t *pu32 = (uint32_t *)(uintptr_t)pu;
            uint32_t v = *pu32;

            uint32_t arg1 = v & 0xfffu;
            uint32_t arg2 = ((v >> 12) & 1u) + (((v >> 24) & 0x7fu) * 2u);
            uint32_t u5 = CALL(Card_Kind, arg1);

            uint16_t field1 = FIELD(uint16_t, effect, 2);
            uint32_t cmd1 = (uint32_t)((((uint32_t)field1 & 1u) << 15) | 0xdfu);
            CALL(Event_Post, cmd1, u5, arg2, 0);

            uint16_t field2 = FIELD(uint16_t, effect, 2);
            uint32_t cmd2 = (((uint32_t)field2) << 15) | 8u;
            uint32_t bit = (uint32_t)(field2 & 1u);
            CALL(Event_Post, cmd2, bit, 0xe, 0);

            uint32_t v2 = *pu32;
            uint32_t idx = ((v2 >> 12) & 1u) + (((v2 >> 24) & 0x7fu) * 2u);
            CALL(Effect_PushTarget, (uint32_t)(uintptr_t)effect, idx);
            return 0;
        }

        uint8_t bVar = (uint8_t)((uint8_t)(a + 1u) ^ a);
        uint16_t low = (uint16_t)(u2 ^ (uint16_t)bVar);
        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (step_word & 0xffff0000u) | (uint32_t)low;
        return 0;
    }
    default:
        return 1;
    }

    uint32_t gg = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    uint8_t a = (uint8_t)(gg & 0xffu);
    uint8_t bVar = (uint8_t)((uint8_t)(a + 1u) ^ a);
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = gg ^ (uint32_t)bVar;
    return 0;
}
