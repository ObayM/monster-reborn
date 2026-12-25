#include "../decomp.h"

/* clears/sets a few flag bits in the a55080 record, then conditionally sends a 0x14-byte message */
GAME_FN(0x5ad8c0, CDECLCALL, void, sub_5ad8c0, (void)) {
    uint16_t ax = GAME_VAR(uint16_t, 0xa5508e);
    uint32_t ecx = GAME_VAR(uint32_t, 0xa55080);
    GAME_VAR(uint16_t, 0xa55090) &= 0x8000;
    GAME_VAR(uint16_t, 0xa55092) &= 0xff00;
    ax = (uint16_t)((ax & 0xf01d) | 1);
    GAME_VAR(uint16_t, 0xa5508e) = ax;
    if ((ecx & 0x4000) || (GAME_VAR(uint8_t, 0xa5508c) & 4)) {
        CALL(Player_SetFlagBit_579930, ecx & 1, 0x10, 1);
        ecx = GAME_VAR(uint32_t, 0xa55080);
        ax = GAME_VAR(uint16_t, 0xa5508e);
    }
    if (GAME_VAR(uint8_t, 0xa577fa) & 0x10) {
        uint32_t dl = (uint8_t)~GAME_VAR(uint8_t, Duel_Seats);
        if (((dl & 1) ^ (ecx & 1)) == 0) {
            ax = (uint16_t)(ax | 2);
            GAME_VAR(uint16_t, 0xa5508e) = ax;
            CALL(sub_5bd090, 0xf05a, 0xa55080, 0x14);
            GAME_VAR(uint32_t, 0xa58260) = GAME_VAR(uint32_t, 0xa58260) & 0xffffffbf;
        }
    }
}
