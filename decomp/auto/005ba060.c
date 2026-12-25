#include "../decomp.h"

/* what happens by itself after cards moved, 1 while there was something */
GAME_FN(0x5ba060, CDECLCALL, uint32_t, Field_Settle, (void)) {
    uint32_t s, i, p, slot;
    uint8_t a = GAME_VAR(uint8_t, Duel_Phase);

    if ((a & 0x10) && (((GAME_VAR(uint8_t, Duel_Seats) ^ a) & 1) != 0)) {
        return 0;
    }
    if (CALL(Field_UpdateNegation)) return 1;
    CALL(Field_RunCastleOfDarkIllusions, 0xffffffff);
    if (CALL(Field_RunDragonCaptureJar)) return 1;
    if (CALL(Field_RunSolemnWishes)) return 1;
    if (CALL(Field_RunMagicThorn)) return 1;
    if (CALL(Field_RunCoffinSeller)) return 1;
    if (CALL(Field_RunRapidFireMagician)) return 1;
    if (CALL(Field_RunCardOfSafeReturn)) return 1;
    if (CALL(Field_RunCallOfTheDark)) return 1;
    if ((GAME_VAR(uint8_t, Duel_Flags) & 1) == 0) {
        if (CALL(Field_RunOrichalcosShunoros)) return 1;
    }

    for (i = 0; (int32_t)i < 2; i++) {
        s = (GAME_VAR(uint8_t, Duel_Phase) & 1) ^ i;
        if (CALL(Player_HandIsShown, s)) {
            CALL(Player_ChangeFlag, s, 3, 1);
            CALL(Player_ChangeFlag, s, 4, 1);
        } else {
            CALL(Player_ChangeFlag, s, 3, 0);
            if (GAME_VAR(uint8_t, Player_State + (s & 1) * 0xd44) & 0x10) {
                CALL(Hand_PostShuffle, s);
            }
        }
    }

    for (p = 0; (int32_t)p < 2; p++) {
        uint32_t pl = (GAME_VAR(uint8_t, Duel_Phase) & 1) ^ p;
        uint32_t addr = Place_Flags + (pl & 1) * 0xd44;
        for (slot = 0; (int32_t)slot < 5; slot++) {
            if ((GAME_VAR(uint32_t, addr - 6) & 0xfff) != 0) {
                if ((GAME_VAR(uint8_t, addr) & 2) == 0) {
                    CALL(Monster_KeepController, pl, slot);
                }
                CALL(Monster_SettleEquips, pl, slot);
                if (CALL(Monster_SettleController, pl, slot)) return 1;
            }
            addr += 0x90;
        }
    }
    return 0;
}
