#include "../types/duel.h"

/* what happens by itself after cards moved, 1 while there was something */
GAME_FN(0x5ba060, CDECLCALL, uint32_t, Field_Settle, (void)) {
    if (DUEL.phase.over_net && SEATS.viewer != DUEL.phase.player) return 0;
    if (CALL(Field_UpdateNegation)) return 1;
    CALL(Field_RunCastleOfDarkIllusions, 0xffffffff);
    if (CALL(Field_RunDragonCaptureJar)) return 1;
    if (CALL(Field_RunSolemnWishes)) return 1;
    if (CALL(Field_RunMagicThorn)) return 1;
    if (CALL(Field_RunCoffinSeller)) return 1;
    if (CALL(Field_RunRapidFireMagician)) return 1;
    if (CALL(Field_RunCardOfSafeReturn)) return 1;
    if (CALL(Field_RunCallOfTheDark)) return 1;
    if (!(DUEL.flags & (1 << DUEL_FLAG_IN_DAMAGE)) && CALL(Field_RunOrichalcosShunoros)) return 1;

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player = DUEL.phase.player ^ i;
        if (CALL(Player_HandIsShown, player)) {
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 1);
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_SHUFFLE_HAND, 1);
        } else {
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 0);
            if (PLACE_OF(player, PLACE_ITSELF)->state & (1 << PLAYER_FLAG_SHUFFLE_HAND)) CALL(Hand_PostShuffle, player);
        }
    }

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player = DUEL.phase.player ^ i;
        for (uint32_t slot = 0; slot < 5; slot++) {
            Place *place = PLACE_OF(player, slot);
            if (place->card.id) {
                if (!place->face_up) CALL(Monster_KeepController, player, slot);
                CALL(Monster_SettleEquips, player, slot);
                if (CALL(Monster_SettleController, player, slot)) return 1;
            }
        }
    }
    return 0;
}
