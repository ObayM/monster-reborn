/* Current deck file */
#include "../decomp.h"

/* the one DeckStore the game uses */
GAME_FN(0x447870, CDECLCALL, uint32_t, DeckFile_GetCurrent, (void)) {
    return (uint32_t)DeckStore_Instance;
}
