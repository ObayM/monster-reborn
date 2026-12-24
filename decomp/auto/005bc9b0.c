#include "../cards.h"

/* runs a step of what the player is being asked to do; 0 if there's nothing */
#define JOB GAME_VAR(uint16_t, 0xa57810)   /* 1 tell the other player, 2 running, 4 which player, then what it is */
GAME_FN(0x5bc9b0, CDECLCALL, uint32_t, RunQuestion_5bc9b0, (void))
{
    uint32_t done, player = JOB >> 2 & 1, a = GAME_VAR(uint16_t, 0xa57812), b = GAME_VAR(uint16_t, 0xa57814);
#define MINE ((JOB >> 2 & 1) == (GAME_VAR(uint8_t, 0xa54e5c) & 1))
    if (!(JOB & 2)) return 0;
    if (JOB & 1 && !MINE) done = GAME_VAR(uint32_t, 0xa58260) >> 14 & 1;
    else switch (JOB >> 3 & 0x3f) {
    case 1: done = CALL_CDECL(0x5a90e0, player, a, b & 1, b & 2); break;
    case 2: done = CALL_CDECL(0x5a91f0, player, a, b & 1, b & 4, b & 8); break;
    case 3: done = CALL_CDECL(0x5a92d0, player, a, b); break;
    case 4: done = CALL_CDECL(0x5a93c0, player, a, b); break;
    case 5: done = CALL_CDECL(0x5a9b50, player); break;
    case 6: done = CALL_CDECL(0x5a9d20, player, a); break;
    case 7: done = CALL_CDECL(0x5a9f50, player); break;
    case 8: done = CALL_CDECL(0x5a9500, player, a, b); break;
    case 9: done = CALL_CDECL(0x5a9870, player, a); break;
    case 10: done = CALL_CDECL(0x5a99c0, player, a); break;
    case 11: done = CALL_CDECL(0x5aa020, player, a); break;
    case 12: done = CALL_CDECL(0x5a9750, player, a, b); break;
    case 13: done = CALL_CDECL(0x5bc7d0, player, a, b); break;
    case 14: done = CALL_CDECL(0x5a40f0, player, a); break;
    default: return 0;
    }
    if (done) {
        if (JOB & 1 && MINE) CALL_CDECL(0x5bd090, 0xf0a2, 0xa57822, 0x10);
        JOB &= ~2;
    }
    return 1;
}
