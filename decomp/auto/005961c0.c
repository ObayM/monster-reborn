#include "../decomp.h"

/* 592a90 / 592b00 on two of the monsters 59dc50 allows: picked at once for the computer, asked for one after the other
 * from the player. The step is the low byte of a55c8e; returns 1 when done */
GAME_FN(0x5961c0, CDECLCALL, uint32_t, Effect_5961c0, (uint8_t *card)) {
#define STEP GAME_VAR(uint16_t, 0xa55c8e)
#define SET_STEP(to) (STEP ^= ((to) ^ STEP) & 0xff)
    uint32_t player, place;
    switch (GAME_VAR(uint8_t, 0xa55c8e)) {
    case 0: {
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (CALL_CDECL(0x581de0, card, 0, 0) == 0) return 1;
        uint32_t me = FIELD(uint16_t, card, 2) & 1;
        if (GAME_VAR(uint8_t, 0xa54e5c) >> 1 & 3 & 1 << me) {
            uint32_t picked = 0;
            player = me ^ 1;
            for (int side = 0; side < 2; side++, player ^= 1)
                for (place = 0; (int)place <= 4; place++) {
                    if (CALL_CDECL(0x59dc50, card, player, place) == 0) continue;
                    CALL_CDECL(0x592a90, card, player, place);
                    if (++picked >= 2) return 1;
                }
            return 1;
        }
        CALL_CDECL(0x5bf800, 0x92);
        SET_STEP(STEP + 1);
        return 0;
    }
    case 1:
        if (GAME_VAR(uint32_t, 0xa54e54) & 0x102) {
            SET_STEP(STEP - 1);
            return 0;
        }
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 0xe000e0) == 0) return 0;
        player = GAME_VAR(uint32_t, 0xa55044);
        place = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        if (CALL_CDECL(0x59dc50, card, player, place) != 0 && CALL_CDECL(0x592b00, card, player, place) != 0) SET_STEP(STEP + 1);
        return 0;
    case 2:
        CALL_CDECL(0x5bf800, 0x93);
        SET_STEP(STEP + 1);
        return 0;
    case 3:
        if (GAME_VAR(uint32_t, 0xa54e54) & 0x102) {
            SET_STEP(STEP - 1);
            return 0;
        }
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 0xe000e0) == 0) return 0;
        player = GAME_VAR(uint32_t, 0xa55044);
        place = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        if (CALL_CDECL(0x583440, card, 0) == ((place & 0xff) << 8 | (player & 0xff))) return 0;
        if (CALL_CDECL(0x59dc50, card, player, place) == 0) return 0;
        return CALL_CDECL(0x592b00, card, player, place) != 0;
    }
    return 1;
}
