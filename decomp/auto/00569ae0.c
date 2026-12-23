#include "../decomp.h"

/* counts cards matching the given id, skipping no matches (-1) */
GAME_FN(0x569ae0, CDECLCALL, int32_t, Card_CountMatchingAll_569ae0, (uint32_t player, uint32_t cardId)) {
    return (int32_t)CALL_CDECL(0x5699f0, player, cardId, -1);
}
