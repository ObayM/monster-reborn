#include "../decomp.h"

/* Picks the music by mode and the life point difference. */
GAME_FN(0x44c320, CDECLCALL, uint32_t, DuelField_PlayMusic, (void)) {
    uint32_t shown_player = Duel_Seats & 1;
    uint32_t other_player = (~Duel_Seats) & 1;
    int32_t other_life = (int32_t)(uint32_t)GAME_VAR(uint16_t, ADDR(Player_LifePoints) + other_player * 0xd44);
    int32_t shown_life = (int32_t)(uint32_t)GAME_VAR(uint16_t, ADDR(Player_LifePoints) + shown_player * 0xd44);
    int32_t diff = other_life - shown_life;

    if (diff >= 3000) {
        return CALL(Sound_Play, 0x20000008, 0xf);
    }
    if (diff <= -3000) {
        return CALL(Sound_Play, 0x20000007, 0xf);
    }
    switch (Duel_Mode) {
    case 3:
        return CALL(Sound_Play, 0x20000006, 0xf);
    case 1:
        return CALL(Sound_Play, 0x20000005, 0xf);
    default:
        return CALL(Sound_Play, 0x20000004, 0xf);
    }
}
