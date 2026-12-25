#include "../types/duel.h"

/* the word at a player's banished count, the bits of Player_Endings are in its high byte */
#define ENDINGS(player) (*(uint16_t *)(ADDR(Player_BanishedCount) + (uint32_t)(player) * sizeof(Player)))
#define LIFE(player) (*(uint16_t *)(ADDR(Player_LifePoints) + (uint32_t)(player) * sizeof(Player)))
/* a result as it sits in the phase word */
#define RESULT_BITS(result) ((result) << 6)

/* Decides the duel by an empty deck, Exodia, the Destiny Board or life points and stores the result for the player
 * on this screen in the phase word. Returns 1 when the duel is over */
GAME_FN(0x5bc050, CDECLCALL, uint32_t, Duel_CheckWin, (void)) {
    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    uint8_t phase = Duel_Phase;
    uint16_t word;
    uint32_t viewer, other, has;

    /* over the network only the screen of the player whose turn it is decides */
    if ((phase & 0x10) && !((((uint8_t)~(uint8_t)seats) ^ phase) & 1))
        return 0;
    do {
        if ((Player_BanishedCount & 0x100) || (Player1_BanishedCount & 0x100)) {
            viewer = seats & 1;
            word = DUEL.phase.word;
            word |= RESULT_BITS(RESULT_DRAW);
            DUEL.phase.word = word;
            if (!(ENDINGS(viewer) & 0x100)) {
                word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
                DUEL.phase.word = word;
            }
            other = (~seats) & 1;
            if (ENDINGS(other) & 0x100) break;
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
            DUEL.phase.word = word;
            break;
        }

        has = CALL(Player_HasExodia, seats & 1);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(viewer) = (uint16_t)(((has & 1) << 9) | (ENDINGS(viewer) & 0xfdff));
        has = CALL(Player_HasExodia, other);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(other) = (uint16_t)(((has & 1) << 9) | (ENDINGS(other) & 0xfdff));

        if ((Player_BanishedCount & 0x200) || (Player1_BanishedCount & 0x200)) {
            word = DUEL.phase.word;
            word |= RESULT_BITS(RESULT_DRAW);
            DUEL.phase.word = word;
            if (!(ENDINGS(other) & 0x200)) {
                word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
                DUEL.phase.word = word;
            }
            if (ENDINGS(viewer) & 0x200) break;
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
            DUEL.is_over = 1;
            DUEL.phase.word = word;
            return 1;
        }

        has = CALL(Player_HasDestinyBoard, seats & 1);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(viewer) = (uint16_t)(((has & 1) << 10) | (ENDINGS(viewer) & 0xfbff));
        has = CALL(Player_HasDestinyBoard, other);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(other) = (uint16_t)(((has & 1) << 10) | (ENDINGS(other) & 0xfbff));

        if ((Player_BanishedCount & 0x400) || (Player1_BanishedCount & 0x400)) {
            word = DUEL.phase.word;
            word |= RESULT_BITS(RESULT_DRAW);
            DUEL.phase.word = word;
            if (!(ENDINGS(other) & 0x400)) {
                word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
                DUEL.phase.word = word;
            }
            if (ENDINGS(viewer) & 0x400) break;
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
            DUEL.phase.word = word;
            break;
        }

        if (Player_LifePoints != 0 && Player1_LifePoints != 0)
            return 0;
        word = DUEL.phase.word;
        word |= RESULT_BITS(RESULT_DRAW);
        DUEL.phase.word = word;
        if (LIFE(viewer) > LIFE(other)) {
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
            DUEL.phase.word = word;
        }
        if (LIFE(viewer) >= LIFE(other)) break;
        word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
        DUEL.is_over = 1;
        DUEL.phase.word = word;
        return 1;
    } while (0);
    DUEL.is_over = 1;
    return 1;
}
