#include "../types/events.h"

/* the low byte of the word is the step, the bytes above it stay */
static inline void BackupAsk_NextStep(void) {
    uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = word ^ (uint8_t)((word + 1) ^ word);
}

/* Lets the player pick monsters from the graveyard for Backup Soldier. */
GAME_FN(0x595d60, CDECLCALL, uint32_t, Ask_BackupSoldier, (Effect *effect)) {
    uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));

    switch ((uint8_t)word) {
    case 0:
        effect->flags &= 0x1fff;    /* target_count = 0 */
        if (CALL(Selection_Build, FIELD(uint8_t, effect, 2) & 1, KIND_BACKUP_SOLDIER, 0) == 0)
            return 1;
        break;

    case 1:
        if (!IS_COMPUTER(effect->player))
            CALL(Dialog_SetText, STR(0x37, "Select a Monster card that you wish to add to your hand."));
        break;

    case 2: {
        CALL(Selection_Open, effect->player, 0x1a, KIND_BACKUP_SOLDIER, 0);
        uint32_t now = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
        /* on to the next step, and the count of cards above it starts at 0 */
        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (now & 0xffff0000) | (uint8_t)(now + 1);
        return 0;
    }

    case 3: {   /* one picked card a time, counted in the second byte of the word */
        uint8_t step = (uint8_t)word;
        uint16_t next = (uint16_t)((word & 0xff00) + 0x100);
        uint16_t counted = (uint16_t)(next ^ step);
        uint8_t done = (uint8_t)(word >> 8);

        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (word & 0xffff0000) | counted;

        if (done < Dialog_Answer) {
            uint32_t *picked = (uint32_t *)(uintptr_t)CALL(Selection_GetEntryByNumber, next >> 8);
            uint32_t card = *picked;

            uint32_t serial = (card >> 12 & 1) + (card >> 24 & 0x7f) * 2;
            uint32_t kind = CALL(Card_Kind, card & 0xfff);
            CALL(Event_Post, (uint32_t)(effect->from & 1) << 15 | EVENT_SHOW_GRAVE_CARD, kind, serial, 0);

            uint16_t from = effect->from;
            CALL(Event_Post, (uint32_t)from << 15 | EVENT_LOOK_AT_CARD, from & 1, PLACE_GRAVE, 0);

            /* the card is read again after the calls */
            uint32_t again = *picked;
            CALL(Effect_PushTarget, effect, (again >> 12 & 1) + (again >> 24 & 0x7f) * 2);
            return 0;
        }

        /* no more cards: on to the next step */
        uint8_t changed = (uint8_t)((uint8_t)(step + 1u) ^ step);
        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (word & 0xffff0000) | (uint16_t)(counted ^ changed);
        return 0;
    }

    default:
        return 1;
    }

    BackupAsk_NextStep();
    return 0;
}
